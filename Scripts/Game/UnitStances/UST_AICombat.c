modded class SCR_AIThreatSystem
{
	protected bool m_bUST_Assault;
	protected float m_fUST_SuppressionBefore;
	protected float m_fUST_ShotsBefore;

	override void Update(SCR_AIUtilityComponent utility, float timeSlice)
	{
		m_bUST_Assault = SCR_AIGroup.UST_GetStanceOf(utility) == UST_EStance.ASSAULT;
		if (m_bUST_Assault)
		{
			float keep = Math.Max(0, 1 - UST_Stances.GetSettings().m_fExtraRecovery * 0.001 * timeSlice);
			float suppression, shots, injury, endangered;
			GetThreatValues(suppression, shots, injury, endangered);
			SetThreatValues(suppression * keep, shots * keep, injury, endangered);
		}

		super.Update(utility, timeSlice);
	}

	override void ThreatBulletImpact(int count)
	{
		UST_StoreThreat();
		super.ThreatBulletImpact(count);
		UST_ScaleAddedThreat();
	}

	override void ThreatProjectileFlyby(int count)
	{
		UST_StoreThreat();
		super.ThreatProjectileFlyby(count);
		UST_ScaleAddedThreat();
	}

	override void ThreatExplosion(float distance)
	{
		UST_StoreThreat();
		super.ThreatExplosion(distance);
		UST_ScaleAddedThreat();
	}

	override void ThreatShotFired(float distance, int count)
	{
		UST_StoreThreat();
		super.ThreatShotFired(distance, count);
		UST_ScaleAddedThreat();
	}

	protected void UST_StoreThreat()
	{
		float injury, endangered;
		GetThreatValues(m_fUST_SuppressionBefore, m_fUST_ShotsBefore, injury, endangered);
	}

	protected void UST_ScaleAddedThreat()
	{
		if (!m_bUST_Assault)
			return;

		float gain = UST_Stances.GetSettings().m_fSuppressionGain;
		float suppression, shots, injury, endangered;
		GetThreatValues(suppression, shots, injury, endangered);
		suppression = m_fUST_SuppressionBefore + (suppression - m_fUST_SuppressionBefore) * gain;
		shots = m_fUST_ShotsBefore + (shots - m_fUST_ShotsBefore) * gain;
		SetThreatValues(suppression, shots, injury, endangered);
	}
}

modded class SCR_AICombatMoveLogicBase
{
	protected bool UST_IsAssault()
	{
		return SCR_AIGroup.UST_GetStanceOf(m_Utility) == UST_EStance.ASSAULT;
	}

	override protected void SuppressedInCoverLogic()
	{
		SCR_AICombatMoveRequestBase previous = m_State.GetRequest();
		super.SuppressedInCoverLogic();

		SCR_AICombatMoveRequest_ChangeStanceInCover request = SCR_AICombatMoveRequest_ChangeStanceInCover.Cast(m_State.GetRequest());
		if (request && request != previous && UST_IsAssault())
			request.m_f_UserTimer_s *= UST_Stances.GetSettings().GetPinnedTimeScale(request.m_bExposedInCover);
	}

	override protected void PushRequestMove()
	{
		super.PushRequestMove();

		SCR_AICombatMoveRequest_Move request = SCR_AICombatMoveRequest_Move.Cast(m_State.GetRequest());
		if (request && m_eThreatState != EAIThreatState.THREATENED && UST_IsAssault())
			request.m_fMoveDuration_s *= UST_Stances.GetSettings().m_fDashTimeScale;
	}
}

modded class SCR_AICombatMoveLogic_Attack
{
	override protected bool ResolveFailMoveIfNoCover()
	{
		if (IsFirstExecution() || m_eThreatState == EAIThreatState.THREATENED || !UST_IsAssault())
			return super.ResolveFailMoveIfNoCover();

		return false;
	}

	override protected float ResolveStoppedWaitTime(bool inCover, EAIThreatState threat, EWeaponType weaponType)
	{
		float waitTime = super.ResolveStoppedWaitTime(inCover, threat, weaponType);
		if (UST_IsAssault())
			waitTime *= UST_Stances.GetSettings().GetWaitTimeScale(weaponType);

		return waitTime;
	}

	override protected bool MoveToNextPosCondition()
	{
		UST_EStance stance = SCR_AIGroup.UST_GetStanceOf(m_Utility);
		if (stance == UST_EStance.HOLD && !IsFirstExecution())
			return false;

		if (super.MoveToNextPosCondition())
			return true;

		// The base game lets soldiers in formation dash only once per fight, which stalls advances.
		if (stance != UST_EStance.ASSAULT || m_State.IsExecutingRequest() || m_CombatComp.GetCombatMode() == EAIGroupCombatMode.HOLD_FIRE)
			return false;

		if (m_fTargetDist < ResolveOptimalDistance(m_fWeaponMinDist) && m_Target.GetTimeSinceSeen() < 15)
			return false;

		return m_State.m_fTimerStopped_s > ResolveStoppedWaitTime(m_State.m_bInCover, m_eThreatState, m_eWeaponType);
	}
}

modded class SCR_AIObserveThreatSystemBehavior
{
	override protected void SwitchToHighPriorityState(float duration_s)
	{
		if (SCR_AIGroup.UST_GetStanceOf(m_Utility) == UST_EStance.ASSAULT)
			duration_s *= UST_Stances.GetSettings().m_fObserveTimeScale;

		super.SwitchToHighPriorityState(duration_s);
	}
}

modded class SCR_AIGroupUtilityComponent
{
	override bool IsPositionAllowed(vector pos)
	{
		if (!super.IsPositionAllowed(pos))
			return false;

		AIWaypoint waypoint = m_Owner.GetCurrentWaypoint();
		if (SCR_DefendWaypoint.Cast(waypoint))
			return true;

		UST_EStance stance = m_Owner.UST_GetStance();
		if (stance == UST_EStance.HOLD)
			return false;

		if (stance != UST_EStance.ASSAULT || !waypoint || SCR_SearchAndDestroyWaypoint.Cast(waypoint))
			return true;

		if (vector.DistanceXZ(waypoint.GetOrigin(), pos) < waypoint.GetCompletionRadius())
			return true;

		return vector.Distance(m_Owner.GetCenterOfMass(), pos) < UST_Stances.GetSettings().m_fChaseDistance;
	}
}
