class UST_FriendlyQuery
{
	protected Faction m_Faction;
	protected bool m_bFound;

	bool IsFriendlyNear(BaseWorld world, vector position, float radius, Faction faction)
	{
		m_Faction = faction;
		m_bFound = false;
		world.QueryEntitiesBySphere(position, radius, OnEntity, null, EQueryEntitiesFlags.DYNAMIC);
		return m_bFound;
	}

	protected bool OnEntity(IEntity entity)
	{
		SCR_ChimeraCharacter character = SCR_ChimeraCharacter.Cast(entity);
		if (!character || character.GetFaction() != m_Faction || !SCR_AIDamageHandling.IsAlive(character))
			return true;

		m_bFound = true;
		return false;
	}
}

class UST_LauncherTargetVolume : SCR_AISuppressionVolumeSphere
{
	// Aim points can lie outside the sphere, where the base game takes the square root of a negative number.
	override protected void GetYRange(vector position, out float minY, out float maxY)
	{
		float distance = vector.DistanceXZ(m_vPos, position);
		float halfHeight = Math.Sqrt(Math.Max(0, m_fRadius * m_fRadius - distance * distance));
		minY = m_vPos[1] - halfHeight;
		maxY = m_vPos[1] + halfHeight;
	}
}

modded class SCR_AICombatComponent
{
	// Beats high priority attacks (120) but not fleeing from grenades (160).
	protected static const float UST_EXPLOSIVE_PRIORITY = 121;
	protected static const float UST_CHECK_INTERVAL_MS = 1000;
	protected static const float UST_TARGET_MAX_AGE_S = 10;

	protected float m_fUST_NextCheck_ms;

	// The behavior tree can still read the volume after its behavior has been removed.
	protected ref UST_LauncherTargetVolume m_UST_LauncherVolume;

	override void EvaluateWeaponAndTarget(out bool outWeaponEvent, out bool outSelectedTargetChanged,
		out BaseTarget outPrevTarget, out BaseTarget outCurrentTarget,
		out bool outRetreatTargetChanged, out bool outCompartmentChanged)
	{
		super.EvaluateWeaponAndTarget(outWeaponEvent, outSelectedTargetChanged, outPrevTarget, outCurrentTarget, outRetreatTargetChanged, outCompartmentChanged);

		float time = GetGame().GetWorld().GetWorldTime();
		if (time < m_fUST_NextCheck_ms)
			return;

		m_fUST_NextCheck_ms = time + UST_CHECK_INTERVAL_MS;
		UST_TryUseExplosives(time);
	}

	protected void UST_TryUseExplosives(float time)
	{
		SCR_ChimeraAIAgent agent = GetAiAgent();
		if (!agent || !m_Utility || !m_AIInfo)
			return;

		SCR_AIGroup group = SCR_AIGroup.Cast(agent.GetParentGroup());
		if (!group || group.UST_GetStance() == UST_EStance.BALANCED)
			return;

		if (m_AIInfo.HasUnitState(EUnitState.IN_VEHICLE) || m_AIInfo.HasUnitState(EUnitState.IN_TURRET))
			return;

		if (GetCombatMode() == EAIGroupCombatMode.HOLD_FIRE || m_Utility.m_ThreatSystem.GetState() == EAIThreatState.THREATENED)
			return;

		BaseTarget target = GetCurrentTarget();
		if (!target)
			target = GetLastSeenEnemy();

		if (!target || target.IsDisarmed() || target.GetTimeSinceSeen() > UST_TARGET_MAX_AGE_S)
			return;

		SCR_ChimeraCharacter enemy = SCR_ChimeraCharacter.Cast(target.GetTargetEntity());
		if (!enemy || enemy.IsInVehicle() || !SCR_AIDamageHandling.IsConscious(enemy))
			return;

		vector position = target.GetLastSeenPosition();
		float distance = vector.Distance(GetOwner().GetOrigin(), position);
		UST_Settings settings = UST_Stances.GetSettings();

		if (!UST_TryThrowGrenade(group, agent, settings, position, distance, time))
			UST_TryFireLauncher(group, settings, position, distance, time);
	}

	protected bool UST_TryThrowGrenade(SCR_AIGroup group, SCR_ChimeraAIAgent agent, UST_Settings settings, vector position, float distance, float time)
	{
		if (settings.m_fGrenadeCooldown <= 0 || time < group.m_fUST_NextGrenade_ms)
			return false;

		if (distance < settings.m_fGrenadeMinDistance || distance > settings.m_fGrenadeMaxDistance)
			return false;

		if (!HasWeaponOfType(EWeaponType.WT_FRAGGRENADE) || UST_IsFriendlyNear(position, settings.m_fGrenadeSafetyRadius))
			return false;

		group.m_fUST_NextGrenade_ms = time + settings.m_fGrenadeCooldown * 1000;

		SCR_AIGroupInfoComponent groupInfo = SCR_AIGroupInfoComponent.Cast(group.FindComponent(SCR_AIGroupInfoComponent));
		if (groupInfo)
			groupInfo.OnAgentSelectedGrenade(agent);

		m_Utility.AddAction(new SCR_AIThrowGrenadeToBehavior(m_Utility, null, position, EWeaponType.WT_FRAGGRENADE, 0, UST_EXPLOSIVE_PRIORITY, SCR_AIActionBase.PRIORITY_LEVEL_PLAYER));
		return true;
	}

	protected bool UST_TryFireLauncher(SCR_AIGroup group, UST_Settings settings, vector position, float distance, float time)
	{
		if (settings.m_fLauncherCooldown <= 0 || time < group.m_fUST_NextVolley_ms)
			return false;

		if (distance < settings.m_fLauncherMinDistance || distance > settings.m_fLauncherMaxDistance)
			return false;

		if (!UST_WouldSuppressWithLauncher(distance) || UST_IsFriendlyNear(position, settings.m_fLauncherSafetyRadius))
			return false;

		group.m_fUST_NextVolley_ms = time + settings.m_fLauncherCooldown * 1000;

		m_UST_LauncherVolume = new UST_LauncherTargetVolume(position + Vector(0, 0.5, 0), 2);
		SCR_AISuppressBehavior behavior = new SCR_AISuppressBehavior(m_Utility, null, m_UST_LauncherVolume, settings.m_fLauncherVolleyDuration, 1, SCR_AIActionBase.PRIORITY_LEVEL_PLAYER);
		behavior.SetPriority(UST_EXPLOSIVE_PRIORITY);
		m_Utility.AddAction(behavior);
		return true;
	}

	protected bool UST_WouldSuppressWithLauncher(float distance)
	{
		BaseWeaponComponent weapon;
		BaseMagazineComponent magazine;
		int muzzleId;
		EvaluateSuppressionWeapon(EAIUnitType.UnitType_Infantry, distance, weapon, muzzleId, magazine);
		if (!weapon)
			return false;

		if (weapon.GetWeaponType() == EWeaponType.WT_GRENADELAUNCHER)
			return true;

		array<BaseMuzzleComponent> muzzles = {};
		weapon.GetMuzzlesList(muzzles);
		return muzzles.IsIndexValid(muzzleId) && muzzles[muzzleId].GetMuzzleType() == EMuzzleType.MT_UGLMuzzle;
	}

	protected bool UST_IsFriendlyNear(vector position, float radius)
	{
		SCR_ChimeraCharacter character = SCR_ChimeraCharacter.Cast(GetOwner());
		if (!character)
			return false;

		UST_FriendlyQuery query = new UST_FriendlyQuery();
		return query.IsFriendlyNear(character.GetWorld(), position, radius, character.GetFaction());
	}
}
