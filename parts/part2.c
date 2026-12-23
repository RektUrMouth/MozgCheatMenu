// =============================================================================
// PART 2 of 8: ITEMS list, CARS list and vehicle spawn
// =============================================================================

void CheatFilterItems(string filterText)
{
	filterText.ToLower();
	string category = g_CategoryNames[g_CategoryIndex % g_CategoryNames.Count()];
	g_Filtered.Clear();
	for (int i = 0; i < g_CatalogNames.Count(); i++)
	{
		if (category != "ALL" && CheatClassifyPrefab(g_CatalogNames[i]) != category)
			continue;
		string name = g_CatalogNames[i];
		name.ToLower();
		if (filterText == string.Empty || name.Contains(filterText))
			g_Filtered.Insert(i);
	}
	if (g_SelectedIndex >= 0 && g_Filtered.Find(g_SelectedIndex) < 0)
		g_SelectedIndex = -1;
	g_ItemPage = 0;
	CheatUpdateItemList();
}

void CheatCategoryNext()
{
	g_CategoryIndex = (g_CategoryIndex + 1) % g_CategoryNames.Count();
	SetButtonCaption(g_Panel.FindAnyWidget("CheatBtnCategory"), "CheatBtnCategoryCaption",
		"CATEGORY  /  " + g_CategoryNames[g_CategoryIndex]);
	CheatFilterItems("");
}

void CheatUpdateItemList()
{
	if (!g_ItemPopupW)
		return;
	int startIndex = g_ItemPage * ITEMS_PER_PAGE;
	for (int i = 0; i < ITEMS_PER_PAGE; i++)
	{
		ButtonWidget option = ButtonWidget.Cast(g_ItemPopupW.FindAnyWidget("CheatItemOption" + i.ToString()));
		if (!option)
			continue;
		int filteredIndex = startIndex + i;
		bool has = filteredIndex < g_Filtered.Count();
		option.SetVisible(has);
		if (!has)
			continue;
		int itemIndex = g_Filtered[filteredIndex];
		string prefix = "";
		if (itemIndex == g_SelectedIndex)
			prefix = "> ";
		SetButtonCaption(option, "CheatItemOption" + i.ToString() + "Caption", prefix + g_CatalogNames[itemIndex]);
	}
	TextWidget pageLabel = TextWidget.Cast(g_ItemPopupW.FindAnyWidget("CheatItemPageLabel"));
	int maxPage = 0;
	if (!g_Filtered.IsEmpty())
		maxPage = (g_Filtered.Count() - 1) / ITEMS_PER_PAGE;
	if (pageLabel)
		pageLabel.SetText("PAGE " + (g_ItemPage + 1).ToString() + "/" + (maxPage + 1).ToString() + " (" + g_Filtered.Count().ToString() + ")");
}

void CheatSelectItem(int catalogIndex)
{
	if (catalogIndex < 0 || catalogIndex >= g_CatalogNames.Count())
		return;
	g_SelectedIndex = catalogIndex;
	CheatUpdateItemList();
	SetCheatStatus("Selected item: " + g_CatalogNames[catalogIndex]);
}

void PopulateCheatVehicles()
{
	g_VehicleNames.Clear();
	g_VehiclePrefabs.Clear();
	array<string> roots = {"$ArmaReforger:Prefabs/Vehicles/Wheeled", "$ArmaReforger:Prefabs/Vehicles/Helicopters"};
	array<string> seen = {};
	array<string> entries = {};
	foreach (string root : roots)
	{
		CheatScanFolder(root);
		foreach (ResourceName found : g_ScanResults)
		{
			string path = found;
			string lower = path;
			lower.ToLower();
			if (seen.Find(path) >= 0 || lower.Contains("_base"))
				continue;
			if (lower.Contains("/vehparts/") || lower.Contains("/probes/") || lower.Contains("/lights/") || lower.Contains("/dst/"))
				continue;
			seen.Insert(path);
			entries.Insert(CheatDisplayName(path) + "|" + found);
		}
	}
	entries.Sort();
	foreach (string entry : entries)
	{
		array<string> fields = {};
		entry.Split("|", fields, true);
		if (fields.Count() == 2)
		{
			g_VehicleNames.Insert(fields[0]);
			g_VehiclePrefabs.Insert(fields[1]);
		}
	}
	Out("Vehicle scan found " + g_VehicleNames.Count().ToString() + " prefabs.");
}

void RebuildVehFiltered()
{
	g_VehFiltered.Clear();
	for (int i = 0; i < g_VehicleNames.Count(); i++)
		g_VehFiltered.Insert(i);
	g_VehPage = 0;
	CheatUpdateVehicleList();
}

void CheatUpdateVehicleList()
{
	if (!g_VehPopupW)
		return;
	int startIndex = g_VehPage * VEHICLES_PER_PAGE;
	for (int i = 0; i < VEHICLES_PER_PAGE; i++)
	{
		ButtonWidget option = ButtonWidget.Cast(g_VehPopupW.FindAnyWidget("CheatVehOption" + i.ToString()));
		if (!option)
			continue;
		int filteredIndex = startIndex + i;
		bool has = filteredIndex < g_VehFiltered.Count();
		option.SetVisible(has);
		if (!has)
			continue;
		int vehIndex = g_VehFiltered[filteredIndex];
		string prefix = "";
		if (vehIndex == g_VehSelectedIndex)
			prefix = "> ";
		SetButtonCaption(option, "CheatVehOption" + i.ToString() + "Caption", prefix + g_VehicleNames[vehIndex]);
	}
	TextWidget pageLabel = TextWidget.Cast(g_VehPopupW.FindAnyWidget("CheatVehPageLabel"));
	int maxPage = 0;
	if (!g_VehFiltered.IsEmpty())
		maxPage = (g_VehFiltered.Count() - 1) / VEHICLES_PER_PAGE;
	if (pageLabel)
		pageLabel.SetText("PAGE " + (g_VehPage + 1).ToString() + "/" + (maxPage + 1).ToString() + " (" + g_VehFiltered.Count().ToString() + ")");
}

void CheatSelectVehicle(int vehIndex)
{
	if (vehIndex < 0 || vehIndex >= g_VehicleNames.Count())
		return;
	g_VehSelectedIndex = vehIndex;
	CheatUpdateVehicleList();
	SetCheatStatus("Selected vehicle: " + g_VehicleNames[vehIndex]);
}

void CheatSpawnVehicle()
{
	if (g_VehSelectedIndex < 0 || g_VehSelectedIndex >= g_VehiclePrefabs.Count())
	{
		SetCheatStatus("Select a vehicle first.");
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
	vector pos = character.GetOrigin();
	vector angles = character.GetAngles();
	vector mat(4);
	Math3D.AnglesToMatrix(angles, mat);
	vector right = Vector(mat[0][0], mat[0][1], mat[0][2]);
	right[1] = 0;
	if (right.Length() > 0.01)
		right.Normalize();
	vector side = Vector(right[2], 0, -right[0]) * -8.0;
	pos = pos + side;
	pos[1] = GetGame().GetWorld().GetSurfaceY(pos[0], pos[2]);

	Resource resource = Resource.Load(g_VehiclePrefabs[g_VehSelectedIndex]);
	if (!resource || !resource.IsValid())
	{
		SetCheatStatus("FAIL: spawn null");
		return;
	}
	EntitySpawnParams params = new EntitySpawnParams();
	params.TransformMode = ETransformMode.WORLD;
	Math3D.MatrixIdentity4(params.Transform);
	Math3D.AnglesToMatrix(angles, params.Transform);
	params.Transform[3] = pos;
	IEntity spawned = GetGame().SpawnEntityPrefab(resource, null, params);
	if (spawned)
		SetCheatStatus("Spawned " + g_VehicleNames[g_VehSelectedIndex]);
	else
		SetCheatStatus("FAIL: spawn null");
}
