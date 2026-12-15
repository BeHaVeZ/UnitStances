modded class SCR_AIGroup
{
	[RplProp()]
	protected UST_EStance m_eUST_Stance;

	float m_fUST_NextGrenade_ms;
	float m_fUST_NextVolley_ms;

	UST_EStance UST_GetStance()
	{
		return UST_Stances.Resolve(m_eUST_Stance);
	}

	void UST_SetStance_S(UST_EStance stance)
	{
		if (m_eUST_Stance == stance)
			return;

		m_eUST_Stance = stance;
		Replication.BumpMe();
	}

	static UST_EStance UST_GetStanceOf(SCR_AIUtilityComponent utility)
	{
		if (!utility)
			return UST_EStance.BALANCED;

		AIAgent agent = utility.GetAIAgent();
		if (!agent)
			return UST_EStance.BALANCED;

		SCR_AIGroup group = SCR_AIGroup.Cast(agent.GetParentGroup());
		if (!group)
			return UST_EStance.BALANCED;

		return group.UST_GetStance();
	}

	static SCR_AIGroup UST_GetGroupOf(SCR_EditableEntityComponent entity)
	{
		if (!entity)
			return null;

		SCR_EditableEntityComponent editableGroup = entity.GetAIGroup();
		if (!editableGroup)
			return null;

		return SCR_AIGroup.Cast(editableGroup.GetOwner());
	}
}
