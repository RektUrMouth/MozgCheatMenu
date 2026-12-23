// =============================================================================
// PART 6 of 8: AI recruit/release, commanding, faction switch
// =============================================================================

bool CheatCollectAI(IEntity entity)
{
	SCR_ChimeraCharacter character = SCR_ChimeraCharacter.Cast(entity);
	if (!character)
		return true;
	PlayerController pc = GetGame().GetPlayerController();
	if (character == pc.GetControlledEntity())
		return true;
	PlayerManager playerManager = GetGame().GetPlayerManager();
	if (playerManager && playerManager.GetPlayerIdFromControlledEntity(character) > 0)
		return true;
	CharacterControllerComponent controller = character.GetCharacterController();
	if (!controller || controller.GetLifeState() != ECharacterLifeState.ALIVE)
		return true;
	if (!character.FindComponent(RplComponent))
		return true;
	g_FoundAI.Insert(character);
	return true;
}

void CheatRecruitAINow()
{
	SCR_PlayerControllerGroupComponent groupComponent;
	SCR_GroupsManagerComponent groupsManager;
	SCR_AIGroup myGroup;
	if (!CheatGroupContext(groupComponent, groupsManager, myGroup) || !myGroup)
		return;
	if (!myGroup.GetSlave())
	{
		SetCheatStatus("AI sub-group is not ready yet; press RECRUIT again.");
		return;
	}
	PlayerController pc = GetGame().GetPlayerController();
	IEntity local;
	if (pc)
		local = pc.GetControlledEntity();
	if (!local)
		return;
	g_FoundAI.Clear();
	GetGame().GetWorld().QueryEntitiesBySphere(local.GetOrigin(), CHEAT_GROUP_AI_RADIUS, CheatCollectAI);
	int sent;
	foreach (SCR_ChimeraCharacter character : g_FoundAI)
	{
		if (!character || myGroup.GetSlave().IsAIControlledCharacterMember(character))
			continue;
		groupComponent.RequestAddAIAgent(character);
		sent++;
	}
	SetCheatStatus("Recruit requested for " + sent.ToString() + " AI within " + Math.Round(CHEAT_GROUP_AI_RADIUS).ToString() + " m.");
}

void CheatRecruitAI()
{
	SCR_PlayerControllerGroupComponent groupComponent;
	SCR_GroupsManagerComponent groupsManager;
	SCR_AIGroup myGroup;
	if (!CheatGroupContext(groupComponent, groupsManager, myGroup))
		return;
	if (!myGroup)
	{
		SetCheatStatus("Join or create a group first.");
		return;
	}
	if (myGroup.GetSlave())
	{
		CheatRecruitAINow();
		return;
	}
	RplComponent groupRpl = RplComponent.Cast(myGroup.FindComponent(RplComponent));
	if (!groupRpl)
	{
		SetCheatStatus("Your group has no replication component.");
		return;
	}
	groupComponent.RequestCreateSlaveGroup(groupRpl.Id());
	GetGame().GetCallqueue().CallLater(CheatRecruitAINow, 1500, false);
	SetCheatStatus("Creating the AI sub-group, then recruiting...");
}

void CheatReleaseAI()
{
	SCR_PlayerControllerGroupComponent groupComponent;
	SCR_GroupsManagerComponent groupsManager;
	SCR_AIGroup myGroup;
	if (!CheatGroupContext(groupComponent, groupsManager, myGroup))
		return;
	SCR_AIGroup slave;
	if (myGroup)
		slave = myGroup.GetSlave();
	PlayerController pc = GetGame().GetPlayerController();
	IEntity local;
	if (pc)
		local = pc.GetControlledEntity();
	if (!slave || !local)
	{
		SetCheatStatus("You have no AI sub-group.");
		return;
	}
	g_FoundAI.Clear();
	GetGame().GetWorld().QueryEntitiesBySphere(local.GetOrigin(), 20000, CheatCollectAI);
	int sent;
	foreach (SCR_ChimeraCharacter character : g_FoundAI)
	{
		if (!character || !slave.IsAIControlledCharacterMember(character))
			continue;
		groupComponent.RequestRemoveAgent(character);
		sent++;
	}
	SetCheatStatus("Release requested for " + sent.ToString() + " AI.");
}

string CheatGetCommandName(int index)
{
	SCR_CommandingManagerComponent manager = SCR_CommandingManagerComponent.GetInstance();
	if (!manager)
		return "";
	return manager.FindCommandNameFromIndex(index);
}

void CheatUpdateCommandButton()
{
	if (!g_Panel)
		return;
	ButtonWidget button = ButtonWidget.Cast(g_Panel.FindAnyWidget("CheatBtnCmdSelect"));
	if (!button)
		return;
	string label = "COMMAND: (CLICK TO CYCLE)";
	string commandName = CheatGetCommandName(g_CmdIndex);
	if (!commandName.IsEmpty())
		label = "COMMAND " + (g_CmdIndex + 1).ToString() + ": " + commandName;
	SetButtonCaption(button, "CheatBtnCmdSelectCaption", label);
}

void CheatCycleCommand()
{
	SCR_CommandingManagerComponent manager = SCR_CommandingManagerComponent.GetInstance();
	if (!manager || !manager.GetCommandsConfig())
	{
		SetCheatStatus("No commanding manager on this server/scenario.");
		return;
	}
	int count = manager.GetCommandsConfig().GetCommands().Count();
	if (count <= 0)
		return;
	g_CmdIndex = (g_CmdIndex + 1) % count;
	CheatUpdateCommandButton();
	SetCheatStatus("Command: " + CheatGetCommandName(g_CmdIndex));
}

void CheatRunCommand(bool atSelected)
{
	PlayerController controller = GetGame().GetPlayerController();
	if (!controller)
		return;
	SCR_PlayerControllerCommandingComponent commanding = SCR_PlayerControllerCommandingComponent.Cast(
		controller.FindComponent(SCR_PlayerControllerCommandingComponent));
	if (!commanding)
	{
		SetCheatStatus("No commanding component on your player controller.");
		return;
	}
	string commandName = CheatGetCommandName(g_CmdIndex);
	if (commandName.IsEmpty())
	{
		SetCheatStatus("Pick a command first.");
		return;
	}
	IEntity target = controller.GetControlledEntity();
	if (atSelected)
	{
		int playerId;
		if (!CheatConnectedSelectedPlayer(playerId))
			return;
		target = GetGame().GetPlayerManager().GetPlayerControlledEntity(playerId);
	}
	if (!target)
		return;
	commanding.PrepareExecuteCommand(commandName, target.GetOrigin());
	SetCheatStatus("Sent command '" + commandName + "' (recruit AI first).");
}

void CheatSwitchFaction()
{
	PlayerController controller = GetGame().GetPlayerController();
	FactionManager factionManager = GetGame().GetFactionManager();
	if (!controller || !factionManager)
		return;
	SCR_PlayerFactionAffiliationComponent affiliation = SCR_PlayerFactionAffiliationComponent.Cast(
		controller.FindComponent(SCR_PlayerFactionAffiliationComponent));
	if (!affiliation)
	{
		SetCheatStatus("No faction affiliation component.");
		return;
	}
	array<Faction> factions = {};
	factionManager.GetFactionsList(factions);
	Faction current = affiliation.GetAffiliatedFaction();
	int start = factions.Find(current);
	for (int i = 1; i <= factions.Count(); i++)
	{
		Faction candidate = factions[(start + i + factions.Count()) % factions.Count()];
		if (!candidate || candidate == current)
			continue;
		if (affiliation.RequestFaction(candidate))
			SetCheatStatus("Requested faction: " + candidate.GetFactionKey() + " (server may refuse or respawn you).");
		else
			SetCheatStatus("Faction request blocked locally (spawn lock).");
		return;
	}
	SetCheatStatus("No other faction to switch to.");
}
