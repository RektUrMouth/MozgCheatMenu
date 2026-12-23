
// --- Tabs / panel movement --------------------------------------------------
void CheatSetTab(int tab)
{
	if (tab < 0 || tab > 6)
		return;
	g_ActiveTab = tab;
	CheatShowTabWidgets();
	SetButtonCaption(g_Panel.FindAnyWidget("CheatBtnTab" + tab.ToString()), "CheatBtnTab" + tab.ToString() + "Caption", "> " + CheatGetTabName(tab));
}

string CheatGetTabName(int tab)
{
	array<string> names = {"PLAYER", "ITEMS", "CARS", "CHARS", "CHEATS", "WORLD", "GROUP"};
	return names[tab];
}

void SetWidgetVisible(string widgetName, bool visible)
{
	if (!g_Panel)
		return;
	Widget widget = g_Panel.FindAnyWidget(widgetName);
	if (widget)
		widget.SetVisible(visible);
}

void CheatShowTabWidgets()
{
	// Tab 0 PLAYER
	SetWidgetVisible("CheatBtnPlayerRefresh", g_ActiveTab == 0);
	SetWidgetVisible("CheatPlayerPopup", false);
	SetWidgetVisible("CheatBtnTeleport", g_ActiveTab == 5);
	SetWidgetVisible("CheatBtnSupplyBox", g_ActiveTab == 5);
	SetWidgetVisible("CheatBtnMarker", g_ActiveTab == 5);
	SetWidgetVisible("CheatBtnCategory", g_ActiveTab == 1);
	SetWidgetVisible("CheatBtnCatalog", g_ActiveTab == 1);
	SetWidgetVisible("CheatItemPopup", false);
	SetWidgetVisible("CheatBtnSpawn", g_ActiveTab == 1);
	SetWidgetVisible("CheatBtnVehScan", g_ActiveTab == 2);
	SetWidgetVisible("CheatVehPopup", false);
	SetWidgetVisible("CheatBtnVehSpawn", g_ActiveTab == 2);
	SetWidgetVisible("CheatBtnCharScan", g_ActiveTab == 3);
	SetWidgetVisible("CheatCharPopup", false);
	SetWidgetVisible("CheatBtnCharSpawn", g_ActiveTab == 3);
	SetWidgetVisible("CheatBtnGod", g_ActiveTab == 4);
	SetWidgetVisible("CheatBtnGroupJoin", g_ActiveTab == 6);
	SetWidgetVisible("CheatBtnGroupInvite", g_ActiveTab == 6);
	SetWidgetVisible("CheatBtnGroupPromote", g_ActiveTab == 6);
	SetWidgetVisible("CheatBtnGroupKick", g_ActiveTab == 6);
	SetWidgetVisible("CheatBtnGroupRemove", g_ActiveTab == 6);
	SetWidgetVisible("CheatBtnGroupPrivate", g_ActiveTab == 6);
	SetWidgetVisible("CheatBtnGroupDeleteEmpty", g_ActiveTab == 6);
	SetWidgetVisible("CheatBtnGroupFlag", g_ActiveTab == 6);
	SetWidgetVisible("CheatBtnGroupCreate", g_ActiveTab == 6);
	SetWidgetVisible("CheatBtnGroupRecruitAI", g_ActiveTab == 6);
	SetWidgetVisible("CheatBtnGroupReleaseAI", g_ActiveTab == 6);
	SetWidgetVisible("CheatBtnCmdSelect", g_ActiveTab == 6);
	SetWidgetVisible("CheatBtnCmdAtMe", g_ActiveTab == 6);
	SetWidgetVisible("CheatBtnCmdAtSelected", g_ActiveTab == 6);
	SetWidgetVisible("CheatBtnFactionSwitch", g_ActiveTab == 6);
}

void MovePanel(int dx, int dy)
{
	if (!g_Panel)
		return;
	g_PanelX = g_PanelX + dx;
	g_PanelY = g_PanelY + dy;
	if (g_PanelX < 0)
		g_PanelX = 0;
	if (g_PanelY < 0)
		g_PanelY = 0;
	FrameSlot.SetPos(g_Panel, g_PanelX, g_PanelY);
}

// --- GOD MODE tick ----------------------------------------------------------
void CheatGodTick()
{
	if (!g_GodMode)
		return;
	PlayerController pc = GetGame().GetPlayerController();
	IEntity character;
	if (pc)
		character = pc.GetControlledEntity();
	if (!character)
		return;
	SCR_DamageManagerComponent dmg = SCR_DamageManagerComponent.Cast(character.FindComponent(SCR_DamageManagerComponent));
	if (dmg)
		dmg.SetHealthScaled(1.0);
}

void UpdateToggleButtons()
{
	if (!g_Panel)
		return;
	ButtonWidget god = ButtonWidget.Cast(g_Panel.FindAnyWidget("CheatBtnGod"));
	if (god)
	{
		string label = "GOD MODE  /  OFF";
		if (g_GodMode)
			label = "GOD MODE  /  ON";
		SetButtonCaption(god, "CheatBtnGodCaption", label);
	}
}

// --- Click dispatch ---------------------------------------------------------
void HandleCheatClick(string widgetName)
{
	if (widgetName == "CheatBtnClose")
	{
		if (g_Panel)
			g_Panel.SetVisible(false);
		return;
	}
	if (widgetName.IndexOf("CheatBtnTab") == 0)
	{
		string numText = widgetName.Substring(11, widgetName.Length() - 11);
		int tab = numText.ToInt();
		CheatSetTab(tab);
		return;
	}
	if (widgetName == "CheatBtnLeft") { MovePanel(-20, 0); return; }
	if (widgetName == "CheatBtnRight") { MovePanel(20, 0); return; }
	if (widgetName == "CheatBtnUp") { MovePanel(0, -20); return; }
	if (widgetName == "CheatBtnDown") { MovePanel(0, 20); return; }
	if (widgetName == "CheatBtnPlayerRefresh") { RefreshPlayers(); return; }
	if (widgetName == "CheatBtnPlayerPrev")
	{
		if (g_PlayerPage > 0)
			g_PlayerPage--;
		CheatUpdatePlayerList();
		return;
	}
	if (widgetName == "CheatBtnPlayerNext")
	{
		int maxPage = 0;
		if (!g_PlayerIds.IsEmpty())
			maxPage = (g_PlayerIds.Count() - 1) / PLAYERS_PER_PAGE;
		if (g_PlayerPage < maxPage)
			g_PlayerPage++;
		CheatUpdatePlayerList();
		return;
	}
	for (int playerOption = 0; playerOption < PLAYERS_PER_PAGE; playerOption++)
	{
		if (widgetName == "CheatPlayerOption" + playerOption.ToString())
		{
			CheatSelectPlayer(g_PlayerPage * PLAYERS_PER_PAGE + playerOption);
			return;
		}
	}
	if (widgetName == "CheatBtnCategory") { CheatCategoryNext(); return; }
	if (widgetName == "CheatBtnCatalog") { CheatCatalogStart(); return; }
	if (widgetName == "CheatBtnItemPrev")
	{
		if (g_ItemPage > 0)
			g_ItemPage--;
		CheatUpdateItemList();
		return;
	}
	if (widgetName == "CheatBtnItemNext")
	{
		int maxPage = 0;
		if (!g_Filtered.IsEmpty())
			maxPage = (g_Filtered.Count() - 1) / ITEMS_PER_PAGE;
		if (g_ItemPage < maxPage)
			g_ItemPage++;
		CheatUpdateItemList();
		return;
	}
	for (int itemOption = 0; itemOption < ITEMS_PER_PAGE; itemOption++)
	{
		if (widgetName == "CheatItemOption" + itemOption.ToString())
		{
			int filteredIndex = g_ItemPage * ITEMS_PER_PAGE + itemOption;
			if (filteredIndex < g_Filtered.Count())
				CheatSelectItem(g_Filtered[filteredIndex]);
			return;
		}
	}
	if (widgetName == "CheatBtnSpawn") { CheatSpawnSelected(); return; }
	if (widgetName == "CheatBtnVehScan") { PopulateCheatVehicles(); RebuildVehFiltered(); return; }
	if (widgetName == "CheatBtnVehPrev")
	{
		if (g_VehPage > 0)
			g_VehPage--;
		CheatUpdateVehicleList();
		return;
	}
	if (widgetName == "CheatBtnVehNext")
	{
		int maxPage = 0;
		if (!g_VehFiltered.IsEmpty())
			maxPage = (g_VehFiltered.Count() - 1) / VEHICLES_PER_PAGE;
		if (g_VehPage < maxPage)
			g_VehPage++;
		CheatUpdateVehicleList();
		return;
	}
	for (int vehOption = 0; vehOption < VEHICLES_PER_PAGE; vehOption++)
	{
		if (widgetName == "CheatVehOption" + vehOption.ToString())
		{
			int filteredIndex = g_VehPage * VEHICLES_PER_PAGE + vehOption;
			if (filteredIndex < g_VehFiltered.Count())
				CheatSelectVehicle(g_VehFiltered[filteredIndex]);
			return;
		}
	}
	if (widgetName == "CheatBtnVehSpawn") { CheatSpawnVehicle(); return; }
	if (widgetName == "CheatBtnCharScan") { PopulateCheatCharacters(); RebuildCharFiltered(); return; }
	if (widgetName == "CheatBtnCharPrev")
	{
		if (g_CharPage > 0)
			g_CharPage--;
		CheatUpdateCharList();
		return;
	}
	if (widgetName == "CheatBtnCharNext")
	{
		int maxPage = 0;
		if (!g_CharFiltered.IsEmpty())
			maxPage = (g_CharFiltered.Count() - 1) / CHARS_PER_PAGE;
		if (g_CharPage < maxPage)
			g_CharPage++;
		CheatUpdateCharList();
		return;
	}
	for (int charOption = 0; charOption < CHARS_PER_PAGE; charOption++)
	{
		if (widgetName == "CheatCharOption" + charOption.ToString())
		{
			int filteredIndex = g_CharPage * CHARS_PER_PAGE + charOption;
			if (filteredIndex < g_CharFiltered.Count())
				CheatSelectChar(g_CharFiltered[filteredIndex]);
			return;
		}
	}
	if (widgetName == "CheatBtnCharSpawn") { CheatSpawnCharacter(); return; }
	if (widgetName == "CheatBtnGod")
	{
		g_GodMode = !g_GodMode;
		UpdateToggleButtons();
		if (g_GodMode)
			SetCheatStatus("GOD MODE ON.");
		else
			SetCheatStatus("GOD MODE OFF.");
		return;
	}
	if (widgetName == "CheatBtnTeleport") { CheatTeleportToPlayer(); return; }
	if (widgetName == "CheatBtnSupplyBox") { CheatSpawnSupplyBox(); return; }
	if (widgetName == "CheatBtnMarker") { CheatMarkerAtMe(); return; }
	if (widgetName == "CheatBtnGroupJoin") { CheatGroupJoinSelected(); return; }
	if (widgetName == "CheatBtnGroupInvite") { CheatGroupInviteSelected(); return; }
	if (widgetName == "CheatBtnGroupPromote") { CheatGroupManageSelected(0); return; }
	if (widgetName == "CheatBtnGroupKick") { CheatGroupManageSelected(1); return; }
	if (widgetName == "CheatBtnGroupRemove") { CheatGroupManageSelected(2); return; }
	if (widgetName == "CheatBtnGroupPrivate") { CheatGroupTogglePrivate(); return; }
	if (widgetName == "CheatBtnGroupDeleteEmpty") { CheatGroupDeleteEmpty(); return; }
	if (widgetName == "CheatBtnGroupFlag") { CheatGroupNextFlag(); return; }
	if (widgetName == "CheatBtnGroupCreate") { CheatGroupCreate(); return; }
	if (widgetName == "CheatBtnGroupRecruitAI") { CheatRecruitAI(); return; }
	if (widgetName == "CheatBtnGroupReleaseAI") { CheatReleaseAI(); return; }
	if (widgetName == "CheatBtnCmdSelect") { CheatCycleCommand(); return; }
	if (widgetName == "CheatBtnCmdAtMe") { CheatRunCommand(false); return; }
	if (widgetName == "CheatBtnCmdAtSelected") { CheatRunCommand(true); return; }
	if (widgetName == "CheatBtnFactionSwitch") { CheatSwitchFaction(); return; }
}
