modded class SCR_ContextActionsEditorComponentClass
{
	protected ref array<ref UST_StanceContextAction> m_aUST_StanceActions;

	protected array<ref UST_StanceContextAction> UST_GetStanceActions()
	{
		if (!m_aUST_StanceActions)
		{
			m_aUST_StanceActions = {};
			m_aUST_StanceActions.Insert(UST_StanceContextAction.Create(UST_EStance.ASSAULT, "Push forward under fire and keep going to the waypoint", "{36106BA9CF5483B0}UI/Textures/Editor/Toolbar/Commanding/Toolbar_Commanding_Waypoint_Attack.edds"));
			m_aUST_StanceActions.Insert(UST_StanceContextAction.Create(UST_EStance.BALANCED, "Use cover and advance carefully", "{2006D8738EA93571}UI/Textures/Editor/Toolbar/Commanding/Toolbar_Commanding_Waypoint_Move.edds"));
			m_aUST_StanceActions.Insert(UST_StanceContextAction.Create(UST_EStance.HOLD, "Fight from the current position, don't chase", "{6FAED0D746483096}UI/Textures/Editor/Toolbar/Commanding/Toolbar_Commanding_Waypoint_Defend.edds"));
		}
		return m_aUST_StanceActions;
	}

	override int GetActions(out notnull array<SCR_BaseEditorAction> outActions)
	{
		super.GetActions(outActions);

		foreach (UST_StanceContextAction action : UST_GetStanceActions())
		{
			outActions.Insert(action);
		}
		return outActions.Count();
	}

	override SCR_BaseEditorAction GetAction(int index)
	{
		int stanceIndex = index - m_ActionsSorted.Count();
		array<ref UST_StanceContextAction> actions = UST_GetStanceActions();
		if (actions.IsIndexValid(stanceIndex))
			return actions[stanceIndex];

		return super.GetAction(index);
	}

	override int FindAction(SCR_BaseEditorAction action)
	{
		UST_StanceContextAction stanceAction = UST_StanceContextAction.Cast(action);
		if (stanceAction)
			return m_ActionsSorted.Count() + UST_GetStanceActions().Find(stanceAction);

		return super.FindAction(action);
	}
}
