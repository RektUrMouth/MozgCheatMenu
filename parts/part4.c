// =============================================================================
// PART 4 of 8: WORLD actions (item spawn, teleport, supply box, marker)
// =============================================================================

void CheatSpawnSelected()
{
	if (g_SelectedIndex < 0 || g_SelectedIndex >= g_Catalog.Count())
	{
		SetCheatStatus("Select an item first.");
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
	SCR_InventoryStorageManagerComponent manager = SCR_InventoryStorageManagerComponent.Cast(
		character.FindComponent(SCR_InventoryStorageManagerComponent));
	if (!manager)
	{
		SetCheatStatus("No inventory manager.");
		return;
	}
	if (manager.TrySpawnPrefabToStorage(g_Catalog[g_SelectedIndex], null, -1, EStoragePurpose.PURPOSE_ANY, null, 1))
	{
		SetCheatStatus("Spawned to inventory: " + g_CatalogNames[g_SelectedIndex]);
		return;
	}
	Resource resource = Resource.Load(g_Catalog[g_SelectedIndex]);
	if (!resource || !resource.IsValid())
	{
		SetCheatStatus("FAIL: spawn null");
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
	EntitySpawnParams params = new EntitySpawnParams();
	params.TransformMode = ETransformMode.WORLD;
	Math3D.MatrixIdentity4(params.Transform);
	Math3D.AnglesToMatrix(angles, params.Transform);
	params.Transform[3] = pos;
	if (GetGame().SpawnEntityPrefab(resource, null, params))
		SetCheatStatus("Spawned on ground: " + g_CatalogNames[g_SelectedIndex]);
	else
		SetCheatStatus("FAIL: spawn null");
}

void CheatTeleportToPlayer()
{
	if (g_SelectedPlayerId <= 0)
	{
		SetCheatStatus("Select a player first.");
		return;
	}
	PlayerManager playerManager = GetGame().GetPlayerManager();
	if (!playerManager)
		return;
	IEntity target = playerManager.GetPlayerControlledEntity(g_SelectedPlayerId);
	if (!target)
	{
		SetCheatStatus("Selected player has no controlled entity.");
		return;
	}
	SCR_Global.TeleportLocalPlayer(target.GetOrigin());
	SetCheatStatus("Teleported to player ID " + g_SelectedPlayerId.ToString() + ".");
}

void CheatSpawnSupplyBox()
{
	PlayerController pc = GetGame().GetPlayerController();
	IEntity character;
	if (pc)
		character = pc.GetControlledEntity();
	if (!character)
	{
		SetCheatStatus("No controlled character.");
		return;
	}
	vector pos = character.GetOrigin();
	pos[0] = pos[0] + 2.0;
	pos[1] = GetGame().GetWorld().GetSurfaceY(pos[0], pos[2]);
	Resource resource = Resource.Load(SUPPLY_BOX_PREFAB);
	if (!resource || !resource.IsValid())
	{
		SetCheatStatus("FAIL: spawn null");
		return;
	}
	EntitySpawnParams params = new EntitySpawnParams();
	params.TransformMode = ETransformMode.WORLD;
	Math3D.MatrixIdentity4(params.Transform);
	params.Transform[3] = pos;
	if (GetGame().SpawnEntityPrefab(resource, null, params))
		SetCheatStatus("Spawned supply box.");
	else
		SetCheatStatus("FAIL: spawn null");
}

void CheatMarkerAtMe()
{
	PlayerController pc = GetGame().GetPlayerController();
	IEntity character;
	if (pc)
		character = pc.GetControlledEntity();
	if (!character)
	{
		SetCheatStatus("No controlled character.");
		return;
	}
	SCR_MapMarkerManagerComponent markerManager = SCR_MapMarkerManagerComponent.GetInstance();
	if (!markerManager)
	{
		SetCheatStatus("Map marker manager unavailable.");
		return;
	}
	SCR_MapMarkerBase marker = new SCR_MapMarkerBase();
	marker.SetType(SCR_EMapMarkerType.PLACED_CUSTOM);
	marker.SetRotation(0);
	marker.SetColorEntry(0);
	marker.SetIconEntry(0);
	marker.SetCustomText("MOZG");
	vector origin = character.GetOrigin();
	marker.SetWorldPos(origin[0], origin[2]);
	ChimeraWorld world = ChimeraWorld.CastFrom(GetGame().GetWorld());
	if (world)
		marker.SetTimestamp(world.GetServerTimestamp());
	markerManager.InsertStaticMarker(marker, false);
	SetCheatStatus("Marker MOZG placed at your position.");
}
