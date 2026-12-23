//=============================================================================
// MOZG CHEAT MENU — FIELD CONTROL clone (Arma Reforger, Enforce Script)
// Single-file script. Panel opens with the inventory (Tab). Prints use "M " prefix.
// PART 1 of N: globals, helpers, handler class, prefab scan/catalog.
//=============================================================================

void Out(string msg)
{
	PrintFormat("%1", "M " + msg);
}

// --- Globals ---------------------------------------------------------------
WorkspaceWidget g_WS;
Widget g_Panel;
TextWidget g_Status;
ref CheatMenuHandler g_Handler;

Widget g_PlayerPopupW;
Widget g_ItemPopupW;
Widget g_VehPopupW;
Widget g_CharPopupW;

bool g_GodMode;
string g_LastStatus;
int g_ActiveTab;

ref array<int> g_PlayerIds = new array<int>();
ref array<string> g_PlayerLabels = new array<string>();
int g_SelectedPlayerId;
int g_PlayerPage;

ref array<ResourceName> g_Catalog = new array<ResourceName>();
ref array<string> g_CatalogNames = new array<string>();
bool g_CatalogSearching;
int g_CategoryIndex;
ref array<string> g_CategoryNames = {"ALL", "WEAPONS", "MAGAZINES", "ITEMS"};
ref array<int> g_Filtered = new array<int>();
int g_SelectedIndex;
int g_ItemPage;

ref array<string> g_VehicleNames = new array<string>();
ref array<ResourceName> g_VehiclePrefabs = new array<ResourceName>();
ref array<int> g_VehFiltered = new array<int>();
int g_VehSelectedIndex;
int g_VehPage;
bool g_VehLoaded;

ref array<string> g_CharNames = new array<string>();
ref array<ResourceName> g_CharPrefabs = new array<ResourceName>();
ref array<int> g_CharFiltered = new array<int>();
int g_CharSelectedIndex;
int g_CharPage;
bool g_CharLoaded;
bool g_CharSpawnWaiting;

ref SCR_InventoryStorageManagerComponent g_InvListener;
IEntity g_BoundEntity;

const string SUPPLY_BOX_PREFAB = "{024ADA8FA4FC92E0}Prefabs/Props/Military/SupplyBox/SupplyPortableContainers/SupplyPortableContainer_01/SupplyPortableContainers_01_medium_item.et";

int g_PanelX = 20;
int g_PanelY = 150;

int g_GroupFlagCounter;
int g_CmdIndex;
ref array<IEntity> g_FoundAI = new array<IEntity>();
const float CHEAT_GROUP_AI_RADIUS = 150.0;

ref array<ResourceName> g_ScanResults = new array<ResourceName>();

const int PLAYERS_PER_PAGE = 6;
const int ITEMS_PER_PAGE = 6;
const int VEHICLES_PER_PAGE = 6;
const int CHARS_PER_PAGE = 6;

// --- Status / caption helpers (declared first so callers always resolve) ---
void SetCheatStatus(string msg)
{
	g_LastStatus = msg;
	Out(msg);
	if (g_Status)
		g_Status.SetText(msg);
}

void SetButtonCaption(Widget button, string captionName, string text)
{
	if (!button)
		return;
	TextWidget caption = TextWidget.Cast(button.FindAnyWidget(captionName));
	if (caption)
		caption.SetText(text);
}

// --- Stale panel cleanup ----------------------------------------------------
void CheatHideStalePanels()
{
	if (!g_WS)
		return;
	Widget stale = g_WS.FindAnyWidget("CheatPanel");
	if (stale && stale != g_Panel)
		stale.SetVisible(false);
}

void CheatCleanupTick()
{
	CheatHideStalePanels();
	GetGame().GetCallqueue().CallLater(CheatCleanupTick, 2000, false);
}

// --- Prefab classification --------------------------------------------------
string CheatClassifyPrefab(string path)
{
	string lower = path;
	lower.ToLower();
	if (lower.Contains("/magazines/") || lower.Contains("magazine"))
		return "MAGAZINES";
	if (lower.Contains("/weapons/") || lower.Contains("/rifles/") || lower.Contains("/handguns/")
		|| lower.Contains("/machineguns/") || lower.Contains("/launchers/"))
		return "WEAPONS";
	return "ITEMS";
}

string CheatDisplayName(string path)
{
	array<string> parts = {};
	path.Split("/", parts, true);
	string name = path;
	if (!parts.IsEmpty())
		name = parts[parts.Count() - 1];
	if (name.EndsWith(".et"))
		name = name.Substring(0, name.Length() - 3);
	name.Replace("_", " ");
	return name;
}

string CheatShortName(ResourceName prefab)
{
	return CheatDisplayName(prefab);
}

// --- Resource scan ----------------------------------------------------------
void CheatScanCallback(ResourceName resourceName, string exactPath = "")
{
	g_ScanResults.Insert(resourceName);
}

void CheatScanFolder(string rootPath)
{
	g_ScanResults.Clear();
	SearchResourcesFilter filter = new SearchResourcesFilter();
	filter.rootPath = rootPath;
	filter.fileExtensions = {"et"};
	filter.recursive = true;
	ResourceDatabase.SearchResources(filter, CheatScanCallback);
}

void CheatCatalogFound()
{
	g_CatalogSearching = false;
	g_Catalog.Clear();
	g_CatalogNames.Clear();
	foreach (ResourceName res : g_ScanResults)
	{
		string path = res;
		g_Catalog.Insert(res);
		g_CatalogNames.Insert(CheatDisplayName(path));
	}
	Out("Catalog scan found " + g_Catalog.Count().ToString() + " prefabs.");
	CheatFilterItems("");
}

void CheatCatalogStart()
{
	if (g_CatalogSearching)
		return;
	g_CatalogSearching = true;
	SetCheatStatus("Scanning $ArmaReforger:Prefabs ...");
	CheatScanFolder("$ArmaReforger:Prefabs");
	CheatCatalogFound();
}
