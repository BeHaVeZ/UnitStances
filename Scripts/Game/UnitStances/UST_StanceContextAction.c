class UST_StanceContextAction : SCR_SelectedEntitiesContextAction
{
	protected UST_EStance m_eStance;

	static UST_StanceContextAction Create(UST_EStance stance, string description, ResourceName icon)
	{
		UST_StanceContextAction action = new UST_StanceContextAction();
		action.m_eStance = stance;
		action.m_Info = SCR_UIInfo.CreateInfo("Stance: " + UST_Stances.GetName(stance), description, icon);
		return action;
	}

	override bool IsServer()
	{
		return true;
	}

	override bool CanBeShown(SCR_EditableEntityComponent selectedEntity, vector cursorWorldPosition, int flags)
	{
		return SCR_AIGroup.UST_GetGroupOf(selectedEntity) != null;
	}

	override bool CanBePerformed(SCR_EditableEntityComponent selectedEntity, vector cursorWorldPosition, int flags)
	{
		SCR_AIGroup group = SCR_AIGroup.UST_GetGroupOf(selectedEntity);
		return group && group.UST_GetStance() != m_eStance;
	}

	override void Perform(SCR_EditableEntityComponent selectedEntity, vector cursorWorldPosition)
	{
		SCR_AIGroup group = SCR_AIGroup.UST_GetGroupOf(selectedEntity);
		if (!group)
			return;

		group.UST_SetStance_S(m_eStance);
	}
}
