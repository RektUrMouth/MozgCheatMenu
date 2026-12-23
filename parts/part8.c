// =============================================================================
// PART 8 of 8: widget factories, BuildCheatPanel, inventory binding, main()
// =============================================================================

Widget CreateCheatWidget(WidgetType type, string name, int x, int y, int w, int h, Widget parent)
{
	Widget widget;
	Color color = Color.FromInt(Color.WHITE);
	if (parent)
	{
		widget = g_WS.CreateWidget(type, WidgetFlags.VISIBLE, color, 0, parent);
		if (widget)
		{
			FrameSlot.SetPos(widget, x, y);
			FrameSlot.SetSize(widget, w, h);
		}
	}
	else
	{
		widget = g_WS.CreateWidgetInWorkspace(type, x, y, w, h, WidgetFlags.VISIBLE, color, 20000);
	}
	if (!widget)
		return null;
	widget.SetName(name);
	widget.AddHandler(g_Handler);
	return widget;
}

ButtonWidget CreateCheatButton(string name, string label, int x, int y, int w, int h, Widget parent)
{
	ButtonWidget button = ButtonWidget.Cast(CreateCheatWidget(WidgetType.ButtonWidgetTypeID, name, x, y, w, h, parent));
	if (!button)
		return null;
	button.SetDefaultStyle();
	button.SetColorInt(0xFF344255);
	TextWidget caption = TextWidget.Cast(g_WS.CreateWidget(WidgetType.TextWidgetTypeID,
		WidgetFlags.VISIBLE | WidgetFlags.IGNORE_CURSOR, Color.FromInt(Color.WHITE), 0, button));
	if (caption)
	{
		caption.SetName(name + "Caption");
		caption.SetText(label);
		caption.SetColor(Color.FromInt(0xFFEAF1F7));
		caption.SetDesiredFontSize(14);
		caption.SetMinFontSize(9);
		caption.SetTextWrapping(false);
		FrameSlot.SetAnchorMin(caption, 0, 0);
		FrameSlot.SetAnchorMax(caption, 1, 1);
		FrameSlot.SetOffsets(caption, 4, 2, 4, 2);
	}
	return button;
}

TextWidget CreateCheatText(string name, string text, int x, int y, int w, int h, Widget parent)
{
	TextWidget widget = TextWidget.Cast(CreateCheatWidget(WidgetType.TextWidgetTypeID, name, x, y, w, h, parent));
	if (widget)
	{
		widget.SetText(text);
		widget.SetColor(Color.FromInt(0xFFEAF1F7));
		widget.SetDesiredFontSize(14);
		widget.SetMinFontSize(9);
	}
	return widget;
}

void BuildCheatPanel()
{
	g_Panel = CreateCheatWidget(WidgetType.FrameWidgetTypeID, "CheatPanel", g_PanelX, g_PanelY, 640, 640, null);
	if (!g_Panel)
	{
		Out("Could not create cheat panel.");
		return;
	}
	g_Panel.SetColorInt(0xF015202B);

	CreateCheatText("CheatTitle", "MOZG CHEAT MENU", 16, 10, 300, 30, g_Panel);
	CreateCheatButton("CheatBtnClose", "X", 600, 8, 30, 30, g_Panel);

	for (int tab = 0; tab < 7; tab++)
		CreateCheatButton("CheatBtnTab" + tab.ToString(), CheatGetTabName(tab), 16 + tab * 88, 44, 84, 28, g_Panel);

	CreateCheatButton("CheatBtnLeft", "<", 8, 80, 28, 28, g_Panel);
	CreateCheatButton("CheatBtnRight", ">", 604, 80, 28, 28, g_Panel);
	CreateCheatButton("CheatBtnUp", "^", 316, 80, 28, 28, g_Panel);
	CreateCheatButton("CheatBtnDown", "v", 316, 600, 28, 28, g_Panel);

	// PLAYER tab
	CreateCheatButton("CheatBtnPlayerRefresh", "REFRESH PLAYERS", 44, 120, 200, 32, g_Panel);
	g_PlayerPopupW = CreateCheatWidget(WidgetType.FrameWidgetTypeID, "CheatPlayerPopup", 44, 160, 552, 220, g_Panel);
	if (g_PlayerPopupW)
	{
		g_PlayerPopupW.SetColorInt(0xE017212C);
		for (int i = 0; i < PLAYERS_PER_PAGE; i++)
			CreateCheatButton("CheatPlayerOption" + i.ToString(), "", 8, 5 + i * 28, 536, 26, g_PlayerPopupW);
		CreateCheatButton("CheatBtnPlayerPrev", "<", 8, 186, 48, 26, g_PlayerPopupW);
		CreateCheatText("CheatPlayerPageLabel", "PAGE 1/1", 64, 188, 200, 22, g_PlayerPopupW);
		CreateCheatButton("CheatBtnPlayerNext", ">", 496, 186, 48, 26, g_PlayerPopupW);
		g_PlayerPopupW.SetVisible(false);
	}

	// ITEMS tab
	CreateCheatButton("CheatBtnCategory", "CATEGORY  /  ALL", 44, 120, 200, 32, g_Panel);
	CreateCheatButton("CheatBtnCatalog", "CATALOG SCAN", 254, 120, 200, 32, g_Panel);
	g_ItemPopupW = CreateCheatWidget(WidgetType.FrameWidgetTypeID, "CheatItemPopup", 44, 160, 552, 220, g_Panel);
	if (g_ItemPopupW)
	{
		g_ItemPopupW.SetColorInt(0xE017212C);
		for (int i = 0; i < ITEMS_PER_PAGE; i++)
			CreateCheatButton("CheatItemOption" + i.ToString(), "", 8, 5 + i * 28, 536, 26, g_ItemPopupW);
		CreateCheatButton("CheatBtnItemPrev", "<", 8, 186, 48, 26, g_ItemPopupW);
		CreateCheatText("CheatItemPageLabel", "PAGE 1/1", 64, 188, 200, 22, g_ItemPopupW);
		CreateCheatButton("CheatBtnItemNext", ">", 496, 186, 48, 26, g_ItemPopupW);
		g_ItemPopupW.SetVisible(false);
	}
	CreateCheatButton("CheatBtnSpawn", "SPAWN SELECTED", 44, 392, 300, 36, g_Panel);

	// CARS tab
	CreateCheatButton("CheatBtnVehScan", "SCAN VEHICLES", 44, 120, 200, 32, g_Panel);
	g_VehPopupW = CreateCheatWidget(WidgetType.FrameWidgetTypeID, "CheatVehPopup", 44, 160, 552, 220, g_Panel);
	if (g_VehPopupW)
	{
		g_VehPopupW.SetColorInt(0xE017212C);
		for (int i = 0; i < VEHICLES_PER_PAGE; i++)
			CreateCheatButton("CheatVehOption" + i.ToString(), "", 8, 5 + i * 28, 536, 26, g_VehPopupW);
		CreateCheatButton("CheatBtnVehPrev", "<", 8, 186, 48, 26, g_VehPopupW);
		CreateCheatText("CheatVehPageLabel", "PAGE 1/1", 64, 188, 200, 22, g_VehPopupW);
		CreateCheatButton("CheatBtnVehNext", ">", 496, 186, 48, 26, g_VehPopupW);
		g_VehPopupW.SetVisible(false);
	}
	CreateCheatButton("CheatBtnVehSpawn", "SPAWN VEHICLE", 44, 392, 300, 36, g_Panel);

	// CHARS tab
	CreateCheatButton("CheatBtnCharScan", "SCAN CHARACTERS", 44, 120, 200, 32, g_Panel);
	g_CharPopupW = CreateCheatWidget(WidgetType.FrameWidgetTypeID, "CheatCharPopup", 44, 160, 552, 220, g_Panel);
	if (g_CharPopupW)
	{
		g_CharPopupW.SetColorInt(0xE017212C);
		for (int i = 0; i < CHARS_PER_PAGE; i++)
			CreateCheatButton("CheatCharOption" + i.ToString(), "", 8, 5 + i * 28, 536, 26, g_CharPopupW);
		CreateCheatButton("CheatBtnCharPrev", "<", 8, 186, 48, 26, g_CharPopupW);
		CreateCheatText("CheatCharPageLabel", "PAGE 1/1", 64, 188, 200, 22, g_CharPopupW);
		CreateCheatButton("CheatBtnCharNext", ">", 496, 186, 48, 26, g_CharPopupW);
		g_CharPopupW.SetVisible(false);
	}
	CreateCheatButton("CheatBtnCharSpawn", "SPAWN CHARACTER", 44, 392, 300, 36, g_Panel);

	// CHEATS tab
	CreateCheatButton("CheatBtnGod", "GOD MODE  /  OFF", 44, 120, 300, 36, g_Panel);

	// WORLD tab
	CreateCheatButton("CheatBtnTeleport", "TELEPORT TO SELECTED PLAYER", 44, 120, 400, 32, g_Panel);
	CreateCheatButton("CheatBtnSupplyBox", "SPAWN SUPPLY BOX", 44, 160, 400, 32, g_Panel);
	CreateCheatButton("CheatBtnMarker", "MAP MARKER AT ME", 44, 200, 400, 32, g_Panel);

	// GROUP tab
	CreateCheatButton("CheatBtnGroupJoin", "JOIN SELECTED'S GROUP", 44, 120, 280, 30, g_Panel);
	CreateCheatButton("CheatBtnGroupInvite", "INVITE SELECTED", 336, 120, 280, 30, g_Panel);
	CreateCheatButton("CheatBtnGroupPromote", "PROMOTE SELECTED", 44, 156, 280, 30, g_Panel);
	CreateCheatButton("CheatBtnGroupKick", "KICK SELECTED", 336, 156, 280, 30, g_Panel);
	CreateCheatButton("CheatBtnGroupRemove", "REMOVE SELECTED", 44, 192, 280, 30, g_Panel);
	CreateCheatButton("CheatBtnGroupPrivate", "TOGGLE GROUP PRIVATE", 336, 192, 280, 30, g_Panel);
	CreateCheatButton("CheatBtnGroupDeleteEmpty", "DELETE EMPTY GROUPS", 44, 228, 280, 30, g_Panel);
	CreateCheatButton("CheatBtnGroupFlag", "NEXT GROUP FLAG", 336, 228, 280, 30, g_Panel);
	CreateCheatButton("CheatBtnGroupCreate", "CREATE GROUP", 44, 264, 280, 30, g_Panel);
	CreateCheatButton("CheatBtnGroupRecruitAI", "RECRUIT NEARBY AI", 336, 264, 280, 30, g_Panel);
	CreateCheatButton("CheatBtnGroupReleaseAI", "RELEASE MY AI", 44, 300, 280, 30, g_Panel);
	CreateCheatButton("CheatBtnCmdSelect", "COMMAND: (CLICK TO CYCLE)", 44, 340, 572, 30, g_Panel);
	CreateCheatButton("CheatBtnCmdAtMe", "AI COMMAND AT ME", 44, 376, 280, 30, g_Panel);
	CreateCheatButton("CheatBtnCmdAtSelected", "AI COMMAND AT SELECTED", 336, 376, 280, 30, g_Panel);
	CreateCheatButton("CheatBtnFactionSwitch", "SWITCH FACTION", 44, 412, 280, 30, g_Panel);

	// Status line
	g_Status = CreateCheatText("CheatStatus", "Ready.", 16, 610, 600, 24, g_Panel);

	CheatSetTab(0);
	g_Panel.SetVisible(false);
	Out("CHEAT MENU LOADED");
}

void OnCheatInventoryOpenChanged(bool isOpen)
{
	if (!g_Panel || !g_WS)
		return;
	if (isOpen)
	{
		g_Panel.SetVisible(true);
		RefreshPlayers();
		Out("Inventory opened; cheat menu shown.");
		return;
	}
	g_Panel.SetVisible(false);
	Out("Inventory closed; cheat menu hidden.");
}

void RefreshCheatLocalBindings()
{
	PlayerController controller = GetGame().GetPlayerController();
	IEntity controlledEntity;
	if (controller)
		controlledEntity = controller.GetControlledEntity();

	SCR_InventoryStorageManagerComponent inventoryManager;
	if (controlledEntity)
		inventoryManager = SCR_InventoryStorageManagerComponent.Cast(
			controlledEntity.FindComponent(SCR_InventoryStorageManagerComponent));

	if (controlledEntity == g_BoundEntity && inventoryManager == g_InvListener
		&& (inventoryManager || !controlledEntity))
		return;

	if (g_InvListener)
		g_InvListener.m_OnInventoryOpenInvoker.Remove(OnCheatInventoryOpenChanged);

	g_BoundEntity = controlledEntity;
	g_InvListener = inventoryManager;

	if (!inventoryManager)
		return;

	inventoryManager.m_OnInventoryOpenInvoker.Insert(OnCheatInventoryOpenChanged);
	if (GetGame().GetMenuManager()
		&& GetGame().GetMenuManager().FindMenuByPreset(ChimeraMenuPreset.Inventory20Menu))
	{
		OnCheatInventoryOpenChanged(true);
	}
}

void main()
{
	Out("MOZG CHEAT MENU starting.");
	g_WS = GetGame().GetWorkspace();
	if (!g_WS)
	{
		Out("Workspace is unavailable.");
		return;
	}
	PlayerController pc = GetGame().GetPlayerController();
	if (!pc)
	{
		Out("Local PlayerController is unavailable.");
		return;
	}
	IEntity controlledEntity = pc.GetControlledEntity();
	if (!controlledEntity)
	{
		Out("Local controlled entity is unavailable.");
		return;
	}
	g_Handler = new CheatMenuHandler();
	BuildCheatPanel();
	PopulateCheatVehicles();
	RebuildVehFiltered();
	PopulateCheatCharacters();
	RebuildCharFiltered();
	RefreshPlayers();
	RefreshCheatLocalBindings();
	ScriptCallQueue queue = GetGame().GetCallqueue();
	if (queue)
	{
		queue.CallLater(CheatGodTick, 50, true);
		queue.CallLater(RefreshCheatLocalBindings, 500, true);
		queue.CallLater(CheatCleanupTick, 2000, false);
	}
	Out("Ready. Open inventory with Tab to show the cheat menu.");
}
