enum UST_EStance
{
	DEFAULT,
	ASSAULT,
	BALANCED,
	HOLD
}

[BaseContainerProps()]
class UST_Settings
{
	[Attribute("2", UIWidgets.ComboBox, "Stance of groups nobody has picked a stance for", enums: ParamEnumArray.FromEnum(UST_EStance))]
	UST_EStance m_eDefaultStance;

	[Attribute("0.5", UIWidgets.EditBox, "Suppression gained from near misses, explosions and shots, relative to the base game", params: "0 inf", category: "Assault")]
	float m_fSuppressionGain;

	[Attribute("0.1", UIWidgets.EditBox, "Extra share of suppression lost per second. The base game already loses 0.1, so 0.1 doubles the recovery speed", params: "0 1", category: "Assault")]
	float m_fExtraRecovery;

	[Attribute("0.4", UIWidgets.EditBox, "Time spent hiding while pinned in cover, relative to the base game", params: "0 inf", category: "Assault")]
	float m_fHideTimeScale;

	[Attribute("1.75", UIWidgets.EditBox, "Time spent shooting while pinned in cover, relative to the base game", params: "0 inf", category: "Assault")]
	float m_fExposeTimeScale;

	[Attribute("0.35", UIWidgets.EditBox, "Wait between two dashes, relative to the base game", params: "0 inf", category: "Assault")]
	float m_fWaitTimeScale;

	[Attribute("0.7", UIWidgets.EditBox, "Wait between two dashes for machine guns, snipers and launchers, relative to the base game", params: "0 inf", category: "Assault")]
	float m_fSupportWaitTimeScale;

	[Attribute("1.5", UIWidgets.EditBox, "Duration of a dash, relative to the base game", params: "0 inf", category: "Assault")]
	float m_fDashTimeScale;

	[Attribute("0.35", UIWidgets.EditBox, "Time spent looking for the source of incoming fire, relative to the base game", params: "0 inf", category: "Assault")]
	float m_fObserveTimeScale;

	[Attribute("75", UIWidgets.EditBox, "Groups with a waypoint only leave it to attack enemies within this distance in meters", params: "0 inf", category: "Assault")]
	float m_fChaseDistance;

	[Attribute("6", UIWidgets.EditBox, "Seconds between two ordered hand grenades of a group in Assault or Hold. 0 = base game behavior", params: "0 inf", category: "Hand grenades")]
	float m_fGrenadeCooldown;

	[Attribute("12", UIWidgets.EditBox, "Minimum distance to the target in meters", params: "0 40", category: "Hand grenades")]
	float m_fGrenadeMinDistance;

	[Attribute("35", UIWidgets.EditBox, "Maximum distance to the target in meters", params: "0 40", category: "Hand grenades")]
	float m_fGrenadeMaxDistance;

	[Attribute("12", UIWidgets.EditBox, "No grenade when a friendly is within this distance of the target in meters", params: "0 inf", category: "Hand grenades")]
	float m_fGrenadeSafetyRadius;

	[Attribute("7", UIWidgets.EditBox, "Seconds between two ordered launcher volleys of a group in Assault or Hold. 0 = base game behavior", params: "0 inf", category: "Grenade launchers")]
	float m_fLauncherCooldown;

	[Attribute("6", UIWidgets.EditBox, "Duration of a volley in seconds", params: "1 inf", category: "Grenade launchers")]
	float m_fLauncherVolleyDuration;

	[Attribute("40", UIWidgets.EditBox, "Minimum distance to the target in meters", params: "0 inf", category: "Grenade launchers")]
	float m_fLauncherMinDistance;

	[Attribute("250", UIWidgets.EditBox, "Maximum distance to the target in meters", params: "0 inf", category: "Grenade launchers")]
	float m_fLauncherMaxDistance;

	[Attribute("15", UIWidgets.EditBox, "No volley when a friendly is within this distance of the target in meters", params: "0 inf", category: "Grenade launchers")]
	float m_fLauncherSafetyRadius;

	float GetPinnedTimeScale(bool exposed)
	{
		if (exposed)
			return m_fExposeTimeScale;

		return m_fHideTimeScale;
	}

	float GetWaitTimeScale(EWeaponType weaponType)
	{
		switch (weaponType)
		{
			case EWeaponType.WT_MACHINEGUN:
			case EWeaponType.WT_SNIPERRIFLE:
			case EWeaponType.WT_ROCKETLAUNCHER:
			case EWeaponType.WT_GRENADELAUNCHER:
				return m_fSupportWaitTimeScale;
		}

		return m_fWaitTimeScale;
	}
}

class UST_Stances
{
	protected static ref UST_Settings s_DefaultSettings;

	static UST_Settings GetSettings()
	{
		UST_SettingsComponent component = UST_SettingsComponent.GetInstance();
		if (component && component.GetSettings())
			return component.GetSettings();

		if (!s_DefaultSettings)
			s_DefaultSettings = CreateDefaultSettings();

		return s_DefaultSettings;
	}

	static UST_EStance Resolve(UST_EStance stance)
	{
		if (stance == UST_EStance.DEFAULT)
			stance = GetSettings().m_eDefaultStance;

		if (stance == UST_EStance.DEFAULT)
			return UST_EStance.BALANCED;

		return stance;
	}

	static string GetName(UST_EStance stance)
	{
		switch (stance)
		{
			case UST_EStance.ASSAULT: return "Assault";
			case UST_EStance.HOLD: return "Hold";
		}

		return "Balanced";
	}

	// "new" skips the attribute defaults, so the object is created through a container.
	protected static UST_Settings CreateDefaultSettings()
	{
		Resource holder = BaseContainerTools.CreateContainer("UST_Settings");
		if (holder && holder.IsValid())
		{
			UST_Settings settings = UST_Settings.Cast(BaseContainerTools.CreateInstanceFromContainer(holder.GetResource().ToBaseContainer()));
			if (settings)
				return settings;
		}

		Print("[UST] Could not create the default settings.", LogLevel.ERROR);
		return new UST_Settings();
	}
}
