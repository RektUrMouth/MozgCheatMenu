// =============================================================================
// PART 3 of 8: CHARS list and spawn, PLAYER list
// =============================================================================

void PopulateCheatCharacters()
{
	g_CharNames.Clear();
	g_CharPrefabs.Clear();
	array<string> roots = {
		"$ArmaReforger:Prefabs/Characters/Factions/CIV",
		"$ArmaReforger:Prefabs/Characters/Factions/INDFOR/FIA",
		"$ArmaReforger:Prefabs/Characters/Factions/OPFOR/USSR_Army",
		"$ArmaReforger:Prefabs/Characters/Factions/BLUFOR/US_Army"
	};
	array<string> seen = {};
	array<string> entries = {};
	for (int i = 0; i < roots.Count(); i++)
	{
		CheatScanFolder(roots[i]);
		foreach (ResourceName found : g_ScanResults)
		{
			string path = found;
			string lower = path;
			lower.ToLower();
			if (seen.Find(path) >= 0)
				continue;
			if (lower.EndsWith("_base.et"))
				continue;
			if (lower.Contains("/vehparts/") || lower.Contains("/probes/") || lower.Contains("/lights/") || lower.Contains("/dst/"))
				continue;
			seen.Insert(path);
			entries.Insert(i.ToString() + "|" + CheatDisplayName(path) + "|" + found);
		}
	}
	entries.Sort();
	foreach (string entry : entries)
	{
		array<string> fields = {};
		entry.Split("|", fields, true);
		if (fields.Count() == 3)
		{
			g_CharNames.Insert(fields[1]);
			g_CharPrefabs.Insert(fields[2]);
		}
	}
	Out("Character scan found " + g_CharNames.Count().ToString() + " prefabs.");
}

void RebuildCharFiltered()
{
	g_CharFiltered.Clear();
	for (int i = 0; i < g_CharNames.Count(); i++)
		g_CharFiltered.Insert(i);
	g_CharPage = 0;
	CheatUpdateCharList();
}

void CheatUpdateCharList()
{
	if (!g_CharPopupW)
		return;
	int startIndex = g_CharPage * CHARS_PER_PAGE;
	for (int i = 0; i < CHARS_PER_PAGE; i++)
	{
		ButtonWidget option = ButtonWidget.Cast(g_CharPopupW.FindAnyWidget("CheatCharOption" + i.ToString()));
		if (!option)
			continue;
		int filteredIndex = startIndex + i;
		bool has = filteredIndex < g_CharFiltered.Count();
		option.SetVisible(has);
		if (!has)
			continue;
		int charIndex = g_CharFiltered[filteredIndex];
		string prefix = "";
		if (charIndex == g_CharSelectedIndex)
			prefix = "> ";
		SetButtonCaption(option, "CheatCharOption" + i.ToString() + "Caption", prefix + g_CharNames[charIndex]);
	}
	TextWidget pageLabel = TextWidget.Cast(g_CharPopupW.FindAnyWidget("CheatCharPageLabel"));
	int maxPage = 0;
	if (!g_CharFiltered.IsEmpty())
		maxPage = (g_CharFiltered.Count() - 1) / CHARS_PER_PAGE;
	if (pageLabel)
		pageLabel.SetText("PAGE " + (g_CharPage + 1).ToString() + "/" + (maxPage + 1).ToString() + " (" + g_CharFiltered.Count().ToString() + ")");
}

void CheatSelectChar(int charIndex)
{
	if (charIndex < 0 || charIndex >= g_CharNames.Count())
		return;
	g_CharSelectedIndex = charIndex;
	CheatUpdateCharList();
	SetCheatStatus("Selected character: " + g_CharNames[charIndex]);
}

void OnCheatCharSpawned()
{
	if (!g_CharSpawnWaiting)
		return;
	g_CharSpawnWaiting = false;
	SCR_RespawnComponent.SGetOnLocalPlayerSpawned().Remove(OnCheatCharSpawned);
	SetCheatStatus("Character spawned.");
}

void CheatSpawnCharacter()
{
	if (g_CharSelectedIndex < 0 || g_CharSelectedIndex >= g_CharPrefabs.Count())
	{
		SetCheatStatus("Select a character first.");
		return;
	}
	PlayerController pc = GetGame().GetPlayerController();
	IEntity character;
	if (pc)
		character = pc.GetControlledEntity();
	if (!character)
	{
		SetCheatStatus("No controlled character.");
		return;
	}
	SCR_RespawnComponent respawn = SCR_RespawnComponent.SGetLocalRespawnComponent();
	if (!respawn)
	{
		SetCheatStatus("No local RespawnComponent.");
		return;
	}
	vector pos = character.GetOrigin();
	vector angles = character.GetAngles();
	vector mat(4);
	Math3D.AnglesToMatrix(angles, mat);
	vector fwd = Vector(mat[2][0], 0, mat[2][2]);
	if (fwd.Length() > 0.01)
		fwd.Normalize();
	pos = pos + fwd * 2.0;
	pos[1] = GetGame().GetWorld().GetSurfaceY(pos[0], pos[2]);

	SCR_FreeSpawnData data = new SCR_FreeSpawnData(g_CharPrefabs[g_CharSelectedIndex], pos, angles);
	SCR_RespawnComponent.SGetOnLocalPlayerSpawned().Remove(OnCheatCharSpawned);
	SCR_RespawnComponent.SGetOnLocalPlayerSpawned().Insert(OnCheatCharSpawned);
	g_CharSpawnWaiting = true;
	if (!respawn.RequestSpawn(data))
	{
		SCR_RespawnComponent.SGetOnLocalPlayerSpawned().Remove(OnCheatCharSpawned);
		g_CharSpawnWaiting = false;
		SetCheatStatus("SPAWN_NOT_ALLOWED (normal on official servers; test on your own host/editor).");
		return;
	}
	SetCheatStatus("Character spawn requested...");
}

void RefreshPlayers()
{
	int preferred = g_SelectedPlayerId;
	g_PlayerIds.Clear();
	g_PlayerLabels.Clear();
	g_SelectedPlayerId = 0;

	PlayerManager playerManager = GetGame().GetPlayerManager();
	if (!playerManager)
	{
		SetCheatStatus("PlayerManager unavailable.");
		return;
	}
	array<int> ids = {};
	playerManager.GetPlayers(ids);
	PlayerController localController = GetGame().GetPlayerController();
	IEntity localEntity;
	if (localController)
		localEntity = localController.GetControlledEntity();

	foreach (int id : ids)
	{
		string name = playerManager.GetPlayerName(id);
		if (name.IsEmpty())
			name = "Unknown player";
		string label = name + " (ID " + id.ToString() + ")";
		IEntity target = playerManager.GetPlayerControlledEntity(id);
		if (localEntity && target)
			label += " - " + Math.Round(vector.Distance(localEntity.GetOrigin(), target.GetOrigin())).ToString() + " m";
		g_PlayerIds.Insert(id);
		g_PlayerLabels.Insert(label);
	}

	if (g_PlayerIds.IsEmpty())
	{
		CheatUpdatePlayerList();
		SetCheatStatus("No connected players.");
		return;
	}
	int selIndex = g_PlayerIds.Find(preferred);
	if (selIndex < 0 && localController)
		selIndex = g_PlayerIds.Find(localController.GetPlayerId());
	if (selIndex < 0)
		selIndex = 0;
	g_SelectedPlayerId = g_PlayerIds[selIndex];
	g_PlayerPage = selIndex / PLAYERS_PER_PAGE;
	CheatUpdatePlayerList();
	SetCheatStatus("Loaded " + g_PlayerIds.Count().ToString() + " player(s).");
}

void CheatUpdatePlayerList()
{
	if (!g_PlayerPopupW)
		return;
	int startIndex = g_PlayerPage * PLAYERS_PER_PAGE;
	for (int i = 0; i < PLAYERS_PER_PAGE; i++)
	{
		ButtonWidget option = ButtonWidget.Cast(g_PlayerPopupW.FindAnyWidget("CheatPlayerOption" + i.ToString()));
		if (!option)
			continue;
		int playerIndex = startIndex + i;
		bool has = playerIndex < g_PlayerIds.Count();
		option.SetVisible(has);
		if (!has)
			continue;
		string prefix = "";
		if (g_PlayerIds[playerIndex] == g_SelectedPlayerId)
			prefix = "> ";
		SetButtonCaption(option, "CheatPlayerOption" + i.ToString() + "Caption", prefix + g_PlayerLabels[playerIndex]);
	}
	TextWidget pageLabel = TextWidget.Cast(g_PlayerPopupW.FindAnyWidget("CheatPlayerPageLabel"));
	int maxPage = 0;
	if (!g_PlayerIds.IsEmpty())
		maxPage = (g_PlayerIds.Count() - 1) / PLAYERS_PER_PAGE;
	if (pageLabel)
		pageLabel.SetText("PAGE " + (g_PlayerPage + 1).ToString() + "/" + (maxPage + 1).ToString() + " (" + g_PlayerIds.Count().ToString() + ")");
}

void CheatSelectPlayer(int playerIndex)
{
	if (playerIndex < 0 || playerIndex >= g_PlayerIds.Count())
		return;
	g_SelectedPlayerId = g_PlayerIds[playerIndex];
	g_PlayerPage = playerIndex / PLAYERS_PER_PAGE;
	CheatUpdatePlayerList();
	SetCheatStatus("Selected player ID " + g_SelectedPlayerId.ToString() + ".");
}
