// =============================================================================
// PART 5 of 8: GROUP actions (join/invite/manage/private/delete/flag/create)
// =============================================================================

bool CheatGroupContext(out SCR_PlayerControllerGroupComponent groupComponent, out SCR_GroupsManagerComponent groupsManager, out SCR_AIGroup myGroup)
{
	PlayerController pc = GetGame().GetPlayerController();
	groupComponent = SCR_PlayerControllerGroupComponent.GetLocalPlayerControllerGroupComponent();
	groupsManager = SCR_GroupsManagerComponent.GetInstance();
	if (!pc || !groupComponent || !groupsManager)
	{
		SetCheatStatus("Group components unavailable.");
		return false;
	}
	myGroup = groupsManager.GetPlayerGroup(pc.GetPlayerId());
	return true;
}

bool CheatConnectedSelectedPlayer(out int playerId)
{
	playerId = g_SelectedPlayerId;
	PlayerManager playerManager = GetGame().GetPlayerManager();
	if (playerId <= 0 || !playerManager || !playerManager.IsPlayerConnected(playerId))
	{
		SetCheatStatus("Select a connected player first.");
		return false;
	}
	return true;
}

void CheatGroupJoinSelected()
{
	int playerId;
	if (!CheatConnectedSelectedPlayer(playerId))
		return;
	SCR_PlayerControllerGroupComponent groupComponent;
	SCR_GroupsManagerComponent groupsManager;
	SCR_AIGroup myGroup;
	if (!CheatGroupContext(groupComponent, groupsManager, myGroup))
		return;
	SCR_AIGroup target = groupsManager.GetPlayerGroup(playerId);
	if (!target)
	{
		SetCheatStatus("Selected player is not in a group.");
		return;
	}
	if (target == myGroup)
	{
		SetCheatStatus("Already in that group.");
		return;
	}
	groupComponent.RequestJoinGroup(target.GetGroupID());
	if (target.IsPrivate())
	{
		RplComponent groupRpl = RplComponent.Cast(target.FindComponent(RplComponent));
		if (groupRpl)
			groupComponent.PlayerRequestToJoinPrivateGroup(groupRpl.Id());
	}
	SetCheatStatus("Join request sent for group " + target.GetGroupID().ToString() + ".");
}

void CheatGroupInviteSelected()
{
	int playerId;
	if (!CheatConnectedSelectedPlayer(playerId))
		return;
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
	groupComponent.InvitePlayer(playerId);
	SetCheatStatus("Invite sent.");
}

void CheatGroupManageSelected(int action)
{
	int playerId;
	if (!CheatConnectedSelectedPlayer(playerId))
		return;
	SCR_PlayerControllerGroupComponent groupComponent;
	SCR_GroupsManagerComponent groupsManager;
	SCR_AIGroup myGroup;
	if (!CheatGroupContext(groupComponent, groupsManager, myGroup))
		return;
	if (!myGroup)
	{
		SetCheatStatus("You are not in a group.");
		return;
	}
	string verb;
	if (action == 0)
	{
		groupComponent.RequestPromoteLeader(playerId);
		verb = "Promote";
	}
	else if (action == 1)
	{
		groupComponent.RequestKickPlayer(playerId);
		verb = "Kick";
	}
	else
	{
		groupComponent.RequestRemovePlayer(playerId);
		verb = "Remove";
	}
	SetCheatStatus(verb + " request sent (leader only on the server).");
}

void CheatGroupTogglePrivate()
{
	SCR_PlayerControllerGroupComponent groupComponent;
	SCR_GroupsManagerComponent groupsManager;
	SCR_AIGroup myGroup;
	if (!CheatGroupContext(groupComponent, groupsManager, myGroup))
		return;
	if (!myGroup)
	{
		SetCheatStatus("You are not in a group.");
		return;
	}
	bool makePrivate = !myGroup.IsPrivate();
	groupComponent.RequestPrivateGroupChange(makePrivate);
	if (makePrivate)
		SetCheatStatus("Requested: group private.");
	else
		SetCheatStatus("Requested: group public.");
}

void CheatGroupDeleteEmpty()
{
	SCR_PlayerControllerGroupComponent groupComponent;
	SCR_GroupsManagerComponent groupsManager;
	SCR_AIGroup myGroup;
	if (!CheatGroupContext(groupComponent, groupsManager, myGroup))
		return;
	Faction faction = SCR_FactionManager.SGetLocalPlayerFaction();
	if (!faction)
	{
		SetCheatStatus("No local faction.");
		return;
	}
	array<SCR_AIGroup> groups = groupsManager.GetPlayableGroupsByFaction(faction);
	int sent;
	foreach (SCR_AIGroup group : groups)
	{
		if (!group || group == myGroup || group.GetPlayerCount() > 0)
			continue;
		groupComponent.RequestRemoveGroup(group.GetGroupID());
		sent++;
	}
	SetCheatStatus("Remove requested for " + sent.ToString() + " empty group(s).");
}

void CheatGroupNextFlag()
{
	SCR_PlayerControllerGroupComponent groupComponent;
	SCR_GroupsManagerComponent groupsManager;
	SCR_AIGroup myGroup;
	if (!CheatGroupContext(groupComponent, groupsManager, myGroup))
		return;
	if (!myGroup)
	{
		SetCheatStatus("You are not in a group.");
		return;
	}
	SCR_Faction faction = SCR_Faction.Cast(SCR_FactionManager.SGetLocalPlayerFaction());
	array<string> flagNames = {};
	int flagCount;
	if (faction)
		flagCount = faction.GetFlagNames(flagNames);
	if (flagCount < 1)
	{
		SetCheatStatus("Your faction has no group flags.");
		return;
	}
	g_GroupFlagCounter = (g_GroupFlagCounter + 1) % flagCount;
	groupComponent.RequestSetGroupFlag(myGroup.GetGroupID(), g_GroupFlagCounter, true);
	SetCheatStatus("Group flag " + (g_GroupFlagCounter + 1).ToString() + "/" + flagCount.ToString() + " requested.");
}

void CheatGroupCreate()
{
	SCR_PlayerControllerGroupComponent groupComponent;
	SCR_GroupsManagerComponent groupsManager;
	SCR_AIGroup myGroup;
	if (!CheatGroupContext(groupComponent, groupsManager, myGroup))
		return;
	int playerId = GetGame().GetPlayerController().GetPlayerId();
	Faction faction = SCR_FactionManager.SGetPlayerFaction(playerId);
	if (!faction)
	{
		SetCheatStatus("You need a faction first.");
		return;
	}
	array<SCR_EGroupRole> roles = groupsManager.GetAvailableGroupRoles(faction, playerId);
	if (!roles || roles.IsEmpty())
	{
		SetCheatStatus("No group roles available.");
		return;
	}
	SCR_EGroupRole role = roles[0];
	if (roles.Contains(SCR_EGroupRole.NONE))
		role = SCR_EGroupRole.NONE;
	groupComponent.RequestCreateGroupWithData(role, false, "MOZG Squad", "", true);
	SetCheatStatus("Group creation requested.");
}
