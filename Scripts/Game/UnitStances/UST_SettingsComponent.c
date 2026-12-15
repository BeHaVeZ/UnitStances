[ComponentEditorProps(category: "UnitStances", description: "Optional: replaces the default unit stance settings in this world.")]
class UST_SettingsComponentClass : ScriptComponentClass
{
}

class UST_SettingsComponent : ScriptComponent
{
	[Attribute(desc: "Default stance and tuning of all stances")]
	protected ref UST_Settings m_Settings;

	protected static UST_SettingsComponent s_Instance;

	static UST_SettingsComponent GetInstance()
	{
		return s_Instance;
	}

	UST_Settings GetSettings()
	{
		return m_Settings;
	}

	override void OnPostInit(IEntity owner)
	{
		super.OnPostInit(owner);

		if (GetGame().InPlayMode())
			s_Instance = this;
	}

	override void OnDelete(IEntity owner)
	{
		if (s_Instance == this)
			s_Instance = null;

		super.OnDelete(owner);
	}
}
