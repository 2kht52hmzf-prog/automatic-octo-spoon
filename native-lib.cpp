#include <atomic>
#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include <list>
#include <random>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <variant>
#include <type_traits>
#include <vector>
#include <dlfcn.h>
#include <fcntl.h>
#include <pthread.h>
#include <codecvt>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/system_properties.h>
#include <sys/uio.h>
#include <unordered_set>
#include <unistd.h>
#include <jni.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#include <curl/curl.h>
#include <openssl/sha.h>
#include <filesystem>
#include "Includes/dobby.h"
#include "Includes/log.h"
#include "Includes/Utils.h"
#include "Includes/utf8.h"
#include "Includes/oxorany/oxorany_include.h"
#include "Includes/obfusheader.h"
#include "Includes/stringenc.h"
#include "KittyMemory/MemoryPatch.hpp"
#include "KittyMemory/KittyInclude.hpp"
#include "BNM/include/BNM/BasicMonoStructures.hpp"
#include "BNM/include/BNM/UnityStructures.hpp"
#include "Includes/json/json.hpp"
#include "ImGui/Fonts/Roboto-Regular.h"
#include "ImGui/Fonts/IconsFontAwesome6.h"
#include "ImGui/Fonts/fa-solid-900.h"
#include "ImGui/imgui.h"
#include "ImGui/box_shadow.cpp"
#include "ImGui/backends/imgui_impl_android.h"
#include "ImGui/backends/imgui_impl_opengl3.h"
//#include "ImGui/ImGuiNotify.h"
#include "vectorz.h"

#ifdef OXORANY_DISABLE_OBFUSCATION
#define DEBUG_BUILD
#endif

#ifdef DEBUG_BUILD
#define _(a) a
#else
#define _ oxorany
#endif

#define s2o(str) stoul(str, _(nullptr), _(16))
#define _o(ostr) s2o(_(ostr))

#define TRUE _("0100A0E31EFF2FE1")
#define FALSE _("0000A0E31EFF2FE1")
#define NOP _("00F020E3")
#define CMPR0R0 _("000050E1")
#define RET _("1EFF2FE1")
#define MOVR0_0 _("0000A0E3")
#define MOVR0_1 _("0100A0E3")

#define HexPatch(ofsd, hexx) MemoryPatch::createWithHex(ofsd, hexx).Modify()
#define CreateHexPatch(ofsd, hexx) MemoryPatch::createWithHex(ofsd, hexx)
#define IsObjectAlive BNM::UnityEngine::IsUnityObjectAlive
#define o2m(name, offset) name = reinterpret_cast<decltype(name)>(offset)
#define DHook(offs, voidd, rvoidd) DobbyHook((void*)(offs), (void*)voidd, (void**)&rvoidd)
#define LOAD_SYMBOL(symbol) symbol = reinterpret_cast<decltype(symbol)>(il2cpp.findSymbol(_(#symbol)))

using namespace std;
using namespace ImGui;
using namespace BNM::IL2CPP;
using namespace BNM::Structures;
using namespace BNM::Structures::Unity;
using json = nlohmann::json;
namespace fs = std::filesystem;
#define IsObjectAlive BNM::UnityEngine::IsUnityObjectAlive
int glWidth, glHeight;
bool cheatLoaded = _(false);
bool cheatInit = _(true);
string cheatInitState;
int tab = _(1);
int configInt = _(1);

bool GodMode, CarGodMode, NoScatter, FastBullets, InfinityAmmo, FireRate, LegitFireRate, ShootFragments;
bool RestrictsBypass, PrivateBypass, TankHack, RobotHack, GameSpeedHack, ReachHack;
bool DisableRPG, DisableGren, DisableExProps;
bool VipSpoof, AdminSpoof, SpoofDeviceID, RoleSpoof, DeviceSpoof, SpoofPlayerID;
bool Invisible, SpinBot, SpinBotDayn, SpeedHack, MegaJump, StrafeHelper, InfinityJump, GravityHack;
bool FovHack, ScreenRes, SkyColor, SkyColorRGB, SkyColorRGBSlow;
bool FakeHostAll, CrashRoom, BugAllPlayers, AutoSpamChat, LagChatAll, KickAllChat, FreezeAllProps, UnFreezeAllProps;
bool AntiKick = _(true);
bool PlayerInfoPlus = _(true);
bool InAppSpoof = _(true);
bool LongHack = _(true);
bool ChatCommands = _(true);
int FragmentsCount = _(1);
int PlayerRole = _(0);
int PlayerDevice = _(0);
float LFR_Multiplier = _(0.001);
float RobotSpeed = _(10.0);
float RobotJump = _(10.0);
float GameSpeed = _(1.0);
float PlayerFov = _(60.0);
float Rastyag = _(1.0);
float PlayerSpeed = _(1.0);
float PlayerGravity = _(-30.0);
float PlayerJump = _(1.6);
float AutoSpamChat_CD = _(0.3);
ImVec4 SC_color = ImVec4(_(1.0f), _(0.0f), _(0.0f), _(1.0f));
int SC_state = _(0);
string FakeDeviceID = _("false");
string SpamChatText = _("t.mе/epilogssb2");
bool ignoreChatRestrictions = _(false);
static void* pcs_instance;

bool chams_enable;
int chams_mode = _(0);
vector<string> chams_shaders;
ImVec4 chams_inwall = ImVec4(_(1.0f), _(0.0f), _(0.0f), _(1.0f));
ImVec4 chams_color = ImVec4(_(0.0f), _(1.0f), _(0.0f), _(1.0f));

bool CanUse_CrashRoom;

char userHwid[64] = {
        0xFF, 0xFE, 0xFD, 0xFC, 0xFB, 0xD1, 0xF9, 0xF8,
        0xF7, 0xF4, 0xF4, 0xF4, 0xF3, 0xF9, 0xF1, 0xF0,
        0xEF, 0xEE, 0xED, 0xEC, 0xEB, 0xEA, 0xE9, 0xE8,
        0xE7, 0xE6, 0xE5, 0xE2, 0xE2, 0xE2, 0xE1, 0xE0,
        0xDD, 0xDE, 0xE5, 0xE0, 0xDB, 0xD2, 0xD9, 0xD8,
        0xD7, 0xD6, 0xD5, 0xD6, 0xD3, 0xD2, 0xD1, 0xD0,
        0xCF, 0xCE, 0xCD, 0xCC, 0xCA, 0xCA, 0xC9, 0xC8,
        0xC7, 0xC6, 0xC5, 0xC4, 0xC4, 0xBF, 0xC1, 0xFF
};
char xorHwid[64] = {
        _(0xA3), _(0x7F), _(0xD2), _(0x11), _(0xBC), _(0x45), _(0x90), _(0x6E),
        _(0x1C), _(0xFA), _(0x32), _(0x8B), _(0x99), _(0xDE), _(0x04), _(0x76),
        _(0x5A), _(0xEF), _(0x23), _(0xC1), _(0x3D), _(0x7A), _(0x88), _(0xB5),
        _(0xE9), _(0x0F), _(0x51), _(0x2A), _(0xCD), _(0x6B), _(0x37), _(0x94),
        _(0xAE), _(0x18), _(0xD7), _(0x63), _(0x42), _(0xF0), _(0x29), _(0xB8),
        _(0x0C), _(0xDC), _(0x70), _(0x85), _(0x1A), _(0x67), _(0x39), _(0xAC),
        _(0xFE), _(0x03), _(0xB1), _(0x57), _(0x6D), _(0xE0), _(0x12), _(0x99),
        _(0x5C), _(0x44), _(0x8F), _(0xA8), _(0xCA), _(0x30), _(0xBE), _(0x7D)
};
char perm_CrashRoom[64] = {
        0xFF, 0xF2, 0xE9, 0xFD, 0xFB, 0xD4, 0xF6, 0xF3, // 08
        0xD7, 0xDA, 0xE1, 0xD5, 0xF9, 0xDC, 0xE3, 0xF0, // 16
        0xEF, 0xF4, 0xE6, 0xEC, 0xDB, 0xFA, 0xE2, 0xE5, // 24
        0xF1, 0xD6, 0xED, 0xF7, 0xE8, 0xD3, 0xFE, 0xE4, // 32
        0xD9, 0xDE, 0xD2, 0xDD, 0xD8, 0xD1, 0xFC, 0xD0, // 40
        0xF8, 0xE0, 0xD5, 0xF5, 0xD4, 0xEB, 0xD7, 0xD6, // 48
        0xDA, 0xF3, 0xE7, 0xEE, 0xD2, 0xDC, 0xE9, 0xD8, // 56
        0xFB, 0xE1, 0xFA, 0xF2, 0xF6, 0xF8, 0xF0, 0xFD  // 64
};

bool hideMenu = _(false);
bool imguiDebug = _(false);
const int buildId = _(BUILD_ID);
const string cheatDirectory = _("/data/data/com.SimpleSandbox2/#Epilog Cheat/");
const string userCfg = cheatDirectory + _("config_&.json");

vector<string> s_playerRoles = {_("None"), _("VIP"), _("Tester"), _("Admin"), _("protection")};
vector<string> s_playerDevices = {_("Android"), _("IPhone"), _("Windows"), _("None")};
vector<string> s_serverGameModes = {_("Free"), _("Private"), _("Role Play OLD"), _("Build Battle"), _("Zombie Mod"), _("Death Match"), _("Duel 1x1"), _("Capture Flag Tanks"), _("Cinema"), _("Role Play 0.0.2"), _("Custom"), _("None")};
vector<string> s_espLineStarts = {_("Top"), _("Center"), _("Bottom")};
vector<string> s_chamsModes = {_("Default"), _("Shading"), _("Wireframe"), _("Outline"), _("Visibility Check Outline"), _("Visibility Check Shading"), _("Visibility Check Shading + Outline"), _("пмт про чамсища раскумар ViP")};
vector<const char*> playerRoles;
vector<const char*> playerDevices;
vector<const char*> serverGameModes;
vector<const char*> espLineStarts;
vector<const char*> chamsModes;

struct {
    bool setup;
    int screenWidth;
    int screenHeight;
} egl;

struct {
    MemoryPatch GodMode1, GodMode2, CarGodMode;
    MemoryPatch DisableRPG, DisableGren, DisableExProps;
    MemoryPatch ReachHack, CanGetVehicle;
    MemoryPatch FixGrenades, FixRPG;
} HexPatches;

void (*old_input)(void *event, void *exAb, void *exAc);
void hook_input(void *event, void *exAb, void *exAc) {
    old_input(event, exAb, exAc);
    if (!cheatLoaded) return;
    ImGui_ImplAndroid_HandleTouchEvent((AInputEvent *) event,
                                       {(float) egl.screenWidth / (float) glWidth,
                                        (float) egl.screenHeight / (float) glHeight});
}

int (*old_getWidth)(ANativeWindow *window);
int hook_getWidth(ANativeWindow *window) {
    egl.screenWidth = old_getWidth(window);
    return egl.screenWidth;
}

int (*old_getHeight)(ANativeWindow *window);
int hook_getHeight(ANativeWindow *window) {
    egl.screenHeight = old_getHeight(window);
    return egl.screenHeight;
}

bool isFileExists(const string &filename) {
    struct stat buffer;
    return (stat(filename.c_str(), &buffer) == _(0));
}

bool deleteFile(const string &filename) {
    return (remove(filename.c_str()) == _(0));
}

bool writeFile(const string &filename, const string &content) {
    fs::path filePath(filename);
    fs::path dir = filePath.parent_path();
    if (!dir.empty() && !fs::exists(dir)) {
        try {
            if (!fs::create_directories(dir)) {
                return _(false);
            }
        } catch (const fs::filesystem_error &e) {
            return _(false);
        }
    }
    ofstream file(filename, ios::out | ios::trunc);
    if (!file.is_open()) {
        return _(false);
    }
    file << content;
    return _(true);
}

string readFile(const string &filename) {
    ifstream file(filename, ios::in);
    if (!file.is_open()) {
        return _("");
    }
    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();
    return content;
}

string GenHWID() {
    char prop_desc[PROP_VALUE_MAX];
    __system_property_get(_("ro.build.description"), prop_desc);
    char prop_finger[PROP_VALUE_MAX];
    __system_property_get(_("ro.system.build.fingerprint"), prop_finger);
    char prop_mac[PROP_VALUE_MAX];
    __system_property_get(_("ro.vm.host.mac"), prop_mac);
    char prop_device[PROP_VALUE_MAX];
    __system_property_get(_("ro.product.system.device"), prop_device);
    char prop_increm[PROP_VALUE_MAX];
    __system_property_get(_("ro.build.version.incremental"), prop_increm);
    char prop_platform[PROP_VALUE_MAX];
    __system_property_get(_("ro.board.platform"), prop_platform);
    char prop_serial[PROP_VALUE_MAX];
    __system_property_get(_("ro.boot.serialno"), prop_serial);
    return sha256(string(prop_desc) + prop_finger + prop_mac + prop_device + prop_increm + prop_platform + prop_serial);
}

Color ColorVec4(const ImVec4& c) {
    return Color(c.x, c.y, c.z, c.w);
}

template<typename T>
void SetObscured(uintptr_t location, T value) {
    *(T *) (location) = value;
    *(int *) (location + _(0x4)) = 0;
}

namespace Obscured {
    struct Bool {
        int cryptoKey;
        int hiddenValue;
        bool inited;
        bool fakeValue;
        bool fakeValueActive;
    };

    struct Float {
        int cryptoKey;
        int hiddenValue;
        int ACTkByte4;
        bool inited;
        float fakeValue;
        bool fakeValueActive;
    };

    bool dBool(Obscured::Bool value) {
        if (value.cryptoKey == 0)
            return value.hiddenValue != 0;
        return (value.cryptoKey ^ value.hiddenValue) != 181;
    }

    float dFloat(const Obscured::Float& value) {
        uint32_t result = value.cryptoKey ^ value.hiddenValue;
        return *(float*)&result;
    }
}

namespace Crypto {
    struct Int {
        int cryptoKey;
        int value;
        bool inited;
    };

    struct Int3 {
        int cryptoKey;
        int value;
        int hiddenValue;
        bool inited;
    };

    struct Bool {
        uint8_t cryptoKey;
        uint8_t value;
        bool inited;
    };

    struct Float {
        int cryptoKey;
        int value;
        bool inited;
    };

    struct Vector3 {
        int cryptoKey;
        Unity::Vector3 hiddenValue;
        Unity::Vector3 fakeValue;
        bool inited;
    };

    Crypto::Int nInt(const int& value) {
        return Crypto::Int{value, 0, true};
    }

    int dInt(const Crypto::Int& value) {
        return value.cryptoKey ^ value.value;
    }

    Crypto::Int3 nInt3(const int& value) {
        return Crypto::Int3{0, value, value, true};
    }

    int dInt3(const Crypto::Int3& value) {
        return value.value - value.cryptoKey;
    }

    Crypto::Bool nBool(const bool& value) {
        uint8_t hiddenValue = value ? 18 : 32;
        return Crypto::Bool{0, hiddenValue, true};
    }

    bool dBool(const Crypto::Bool& value) {
        uint8_t decrypted = value.value ^ value.cryptoKey;
        return decrypted != 32;
    }

    Crypto::Float nFloat(const float& value) {
        return Crypto::Float{*(int*)&value, 0, true};
    }

    Crypto::Vector3 nVector3(const Unity::Vector3& value) {
        return Crypto::Vector3{0, value, Unity::Vector3(0.0, 0.0, 0.0), true};
    }
}

int getRandInt(int min, int max) {
    static thread_local mt19937 generator(random_device{}());
    uniform_int_distribution<int> distribution(min, max);
    return distribution(generator);
}

float getRandFloat(float min, float max) {
    static thread_local mt19937 generator(random_device{}());
    uniform_real_distribution<float> distribution(min, max);
    return distribution(generator);
}

string randomPlayFabID() {
    const string chars = _("ABCDEF1234567890");
    random_device rd;
    mt19937 generator(rd());
    uniform_int_distribution<> distribution(0, chars.size() - 1);
    string result;
    for (size_t i = 0; i < _(16); ++i) {
        result += chars[distribution(generator)];
    }
    return result;
}

string randomAndroidID() {
    const string chars = _("abcdef1234567890");
    random_device rd;
    mt19937 generator(rd());
    uniform_int_distribution<> distribution(0, chars.size() - 1);
    string result;
    for (size_t i = 0; i < _(32); ++i) {
        result += chars[distribution(generator)];
    }
    return result;
}

void RGB(ImVec4& color, int& state, int step) {
    static int _255 = _(255);
    static float _255f = _(255.0f);
    int r = int(color.x * _255f);
    int g = int(color.y * _255f);
    int b = int(color.z * _255f);
    switch (state) {
        case 0:
            g += step;
            if (g >= _255) { g = _255; state = 1; }
            break;
        case 1:
            r -= step;
            if (r <= 0) { r = 0; state = 2; }
            break;
        case 2:
            b += step;
            if (b >= _255) { b = _255; state = 3; }
            break;
        case 3:
            g -= step;
            if (g <= 0) { g = 0; state = 4; }
            break;
        case 4:
            r += step;
            if (r >= _255) { r = _255; state = 5; }
            break;
        case 5:
            b -= step;
            if (b <= 0) { b = 0; state = 0; }
            break;
    }
    color.x = r / _255f;
    color.y = g / _255f;
    color.z = b / _255f;
}

struct {
    void* instance;
    void* player;
    int actor;
    string nick;
} piplayer;

Il2CppDomain* (*il2cpp_domain_get)();
Il2CppImage* (*il2cpp_get_corlib)();
Il2CppObject* (*il2cpp_value_box)(Il2CppClass* klass, void* data);
Il2CppObject* (*il2cpp_object_new)(Il2CppClass* klass);
void (*il2cpp_runtime_object_init)(Il2CppObject* object);
Il2CppClass* (*il2cpp_object_get_class)(Il2CppObject* obj);
Il2CppImage* (*il2cpp_assembly_get_image)(Il2CppAssembly* assembly);
Il2CppAssembly* (*il2cpp_domain_assembly_open)(Il2CppDomain* domain, const char* name);
Il2CppClass* (*il2cpp_class_from_name)(Il2CppImage* image, const char* namespaze, const char* name);
MethodInfo* (*il2cpp_class_get_methods)(Il2CppClass* klass, void** iter);
MethodInfo* (*il2cpp_class_get_method_from_name)(Il2CppClass* klass, const char* name, int argsCount);
FieldInfo* (*il2cpp_class_get_field_from_name)(Il2CppClass* klass, const char* name);
void* (*il2cpp_runtime_invoke)(const MethodInfo* method, void* obj, void** params, void** exc);
void (*il2cpp_field_set_value)(void* obj, FieldInfo* field, void* value);
void (*il2cpp_field_static_get_value)(FieldInfo* field, void* output);
Mono::String* (*il2cpp_string_new)(const char* str);
Il2CppArray* (*il2cpp_array_new)(Il2CppClass* elementTypeInfo, il2cpp_array_size_t length);
const char* (*il2cpp_string_chars)(Il2CppString* str);

template<typename T>
void il2cpp_array_set(Il2CppArray* array, int index, T value) {
    ((T*)((char*)array + sizeof(Il2CppArray)))[index] = value;
}

void (*ChatMessage)(void* instance, Mono::String* playerName, Mono::String* textM, uint8_t number);
void* (*get_mainCamera)();
float (*Camera_get_fieldOfView)(void* cam);
void (*Camera_set_fieldOfView)(void* cam, float value);
float (*Camera_get_aspect)(void* cam);
void (*Camera_set_aspect)(void* cam, float value);
void (*Camera_set_clearFlags)(void* cam, int value);
void (*Camera_set_backgroundColor)(void* cam, Color value);
Vector3 (*Camera_WorldToViewportPoint)(void* cam, Vector3 position);
void (*set_timeScale)(float value);
void (*Photon_set_NickName)(Mono::String* value);
void (*Photon_RPC)(void* pview, Mono::String* methodName, int target, Il2CppArray* parameters);
void (*PhotonView_RequestOwnership)(void* pv);
bool (*OpRaiseEvent)(void* instance, uint8_t eventCode, void* customEventContent, void* raiseEventOptions, void* sendOptions);
void (*Room_SetOpen)(void* room, bool value);
void (*Room_SetVisible)(void* room, bool value);
void* (*Room_get_CustomProperties)(void* room);
bool (*Room_set_CustomProperties)(void* room, void* hashtable_props, void* hashtable_excepted, void* webflags);
void* (*Player_get_CustomProperties)(void* player);
bool (*Player_set_CustomProperties)(void* player, void* hashtable_props, void* hashtable_excepted, void* webflags);
void* (*PhotonHashtable_getItem)(void* dict, void* key);
void (*PhotonHashtable_setItem)(void* dict, void* key, void* value);
void (*Rigidbody_set_isKinematic)(void* rb, bool value);
bool (*Behaviour_isActiveAndEnabled)(void* instance);
void* (*MonoBehaviourPun_get_photonView)(void* instance);
void* (*get_LocalPlayer)();
void* (*get_CurrentRoom)();
Vector3 (*Transform_get_position)(void* object);
void* (*Type_GetType)(Mono::String* type);
void* (*Component_GetTransform)(void* object);
Mono::Array<void*> *(*get_OtherPlayers)();
Mono::Array<void*> *(*get_PhotonViews)();
Mono::Array<void**>* (*FindObjectsOfType)(void* type);

#define s2m(str) il2cpp_string_new(str)
#define get_LocalActor() *(int *) ((uintptr_t) get_LocalPlayer() + _(0xC))

bool Dictionary_Add(void* dictObj, void* keyObj, void* valueObj) {
    if (!dictObj || !keyObj || !valueObj) return false;
    Il2CppClass* dictClass = il2cpp_object_get_class((Il2CppObject*)dictObj);
    if (!dictClass) return false;
    MethodInfo* addMethod = il2cpp_class_get_method_from_name(dictClass, _("TryAdd"), _(2));
    if (!addMethod) return false;
    void* args[2] = {(Il2CppObject*)keyObj, (Il2CppObject*)valueObj};
    bool result = il2cpp_runtime_invoke(addMethod, dictObj, args, nullptr);
    return result;
}

void SetRoomProperty(string property, void* value) {
    void* room = get_CurrentRoom();
    void* props = Room_get_CustomProperties(room);
    void* key = s2m(property.c_str());
    Dictionary_Add(props, key, value);
    PhotonHashtable_setItem(props, key, value);
    Room_set_CustomProperties(room, props, nullptr, nullptr);
}

void SetPlayerProperty(void* player, string property, void* value) {
    void* props = Player_get_CustomProperties(player);
    void* key = s2m(property.c_str());
    Dictionary_Add(props, key, value);
    PhotonHashtable_setItem(props, key, value);
    Player_set_CustomProperties(player, props, nullptr, nullptr);
}

void SetRoomGameMode(uint8_t value) {
    Il2CppObject* boxed = il2cpp_value_box(il2cpp_class_from_name(il2cpp_get_corlib(), _("System"), _("Byte")), &value);
    SetRoomProperty(_("g"), boxed);
}

void SetNewHostPlayer(void* player) {
    void* props = Player_get_CustomProperties(player);
    SetRoomProperty(_("h"), PhotonHashtable_getItem(props, s2m(_("a"))));
}

void SetPlayerSkin(void* player, uint16_t id) {
    Il2CppObject* boxed = il2cpp_value_box(il2cpp_class_from_name(il2cpp_get_corlib(), _("System"), _("Int16")), &id);
    SetPlayerProperty(player, _("pPs"), boxed);
}

void SetPlayerHatSkin(void* player, uint8_t id) {
    Il2CppObject* boxed = il2cpp_value_box(il2cpp_class_from_name(il2cpp_get_corlib(), _("System"), _("Byte")), &id);
    SetPlayerProperty(player, _("pHs"), boxed);
}

void SetPlayerBackpackSkin(void* player, uint8_t id) {
    Il2CppObject* boxed = il2cpp_value_box(il2cpp_class_from_name(il2cpp_get_corlib(), _("System"), _("Byte")), &id);
    SetPlayerProperty(player, _("pBs"), boxed);
}

void SetPlayerRole(void* player, int r) {
    uint8_t role = _(0);
    if (r == _(1)) role = _(1);
    else if (r == _(2)) role = _(5);
    else if (r == _(3)) role = _(10);
    else if (r == _(4)) role = _(20);
    Il2CppObject* boxed = il2cpp_value_box(il2cpp_class_from_name(il2cpp_get_corlib(), _("System"), _("Byte")), &role);
    SetPlayerProperty(player, _("s"), boxed);
}

void SetPlayerDevice(void* player, int d) {
    uint16_t device = (uint16_t)d;
    Il2CppObject* boxed = il2cpp_value_box(il2cpp_class_from_name(il2cpp_get_corlib(), _("System"), _("Int16")), &device);
    SetPlayerProperty(player, _("f"), boxed);
}

void SetPlayerTranportOpen(void* player, bool value) {
    Il2CppObject* boxed = il2cpp_value_box(il2cpp_class_from_name(il2cpp_get_corlib(), _("System"), _("Boolean")), &value);
    SetPlayerProperty(player, _("o"), boxed);
}

void CrashPlayer(void* player) {
    void* props = Player_get_CustomProperties(player);
    uint32_t bibb = _(-2147483647);
    Il2CppObject* bib = il2cpp_value_box(il2cpp_class_from_name(il2cpp_get_corlib(), _("System"), _("Int32")), &bibb);
    SetPlayerSkin(player, _(101));
    vector<string> keys = {
            _("a"), _("b"), _("c"), _("d"), _("e"), _("f"), _("g"), _("h"), _("i"), _("j"),
            _("k"), _("l"), _("m"), _("n"), _("o"), _("p"), _("q"), _("r"), _("s"), _("t"),
            _("u"), _("v"), _("w"), _("x"), _("y"), _("z"),
            _("A"), _("B"), _("C"), _("D"), _("E"), _("F"), _("G"), _("H"), _("I"), _("J"),
            _("K"), _("L"), _("M"), _("N"), _("O"), _("P"), _("Q"), _("R"), _("S"), _("T"),
            _("U"), _("V"), _("W"), _("X"), _("Y"), _("Z"),
            _("pPs"), _("pBs"), _("pHs"), _("Team")
    };
    for (size_t i = 0; i < keys.size(); ++i) {
        Dictionary_Add(props, s2m(keys[i].c_str()), bib);
        PhotonHashtable_setItem(props, (Il2CppObject*)s2m(keys[i].c_str()), bib);
    }
    Player_set_CustomProperties(player, props, nullptr, nullptr);
}

void SendChatLocal(string msg, string color = _("#faf0f1")) {
    if (!IsObjectAlive(pcs_instance)) return;
    Mono::String* n = s2m(_("<color=#9919d4>[EpilogCheat]</a>"));
    Mono::String* m = s2m((_("<color=") + color + _(">") + msg + _("</a>")).c_str());
    ignoreChatRestrictions = true;
    ChatMessage(pcs_instance, n, m, -1);
    ignoreChatRestrictions = false;
}

void PlayerSendChatMessage(void* PhotonView, int actorID, string message, int RpcTarget = _(0)) {
    uint8_t actor = (uint8_t)actorID;
    Il2CppObject* actorb = il2cpp_value_box(il2cpp_class_from_name(il2cpp_get_corlib(), _("System"), _("Byte")), &actor);
    Il2CppArray* arr = il2cpp_array_new(il2cpp_class_from_name(il2cpp_get_corlib(), _("System"), _("Object")), _(2));
    il2cpp_array_set(arr, 0, actorb);
    il2cpp_array_set(arr, 1, (Il2CppObject*)s2m(message.c_str()));
    Photon_RPC(PhotonView, s2m(_("MessageMain")), RpcTarget, arr);
}

namespace ESP {
    struct PlayerData {
        void* PlayerIK;
        Vector3 position;
        float health;
        float x;
        float y;
        float z;
    };

    bool Enable = _(false);
    bool Line = _(false);
    int LinePos = _(1);
    float LineSize = _(0.1f);
    ImVec4 LineColor = ImVec4(_(1.0f), _(0.0f), _(0.0f), _(1.0f));
    bool Box = _(false);
    float BoxSize = _(0.1f);
    ImVec4 BoxColor = ImVec4(_(1.0f), _(0.0f), _(0.0f), _(1.0f));
    bool Box3D = _(false);
    ImVec4 Box3DColor = ImVec4(_(1.0f), _(0.0f), _(0.0f), _(1.0f));
    float CurrentFov = _(60.0f);
    vector<ESP::PlayerData> Players;

    void Update() {
        if (!ESP::Enable) { ESP::Players.clear(); return; }
        Mono::Array<void* *>* players = FindObjectsOfType(Type_GetType(s2m(_("bl_PlayerIK"))));
        if (!players) { ESP::Players.clear(); return; }
        int length = players->GetCapacity();
        void*** objects = players->GetData();
        if (length < 1) { ESP::Players.clear(); return; }
        vector<ESP::PlayerData> newESP_Players;
        if (FovHack)
            ESP::CurrentFov = PlayerFov;
        else
            ESP::CurrentFov = Camera_get_fieldOfView(get_mainCamera());
        for (int x = 0; x < length; ++x) {
            void* PlayerIK = objects[x];
            if (!PlayerIK) continue;
            void* transform = Component_GetTransform(PlayerIK);
            Vector3 playerPos = Transform_get_position(transform);
            Vector3 screenPos = Camera_WorldToViewportPoint(get_mainCamera(), playerPos);
            if (screenPos.z < 1.0f) continue;
            void* PlayerNetwork = *(void* *) ((uintptr_t) PlayerIK + _(0x10));
            if (!PlayerNetwork || *(bool *) ((uintptr_t) PlayerNetwork + _(0x54))) continue;
            void* PlayerHealth = *(void* *) ((uintptr_t) PlayerNetwork + _(0x38));
            float health = Obscured::dFloat(*(Obscured::Float *) ((uintptr_t) PlayerHealth + _(0x2C)));
            newESP_Players.push_back({PlayerIK, playerPos, health, screenPos.x, screenPos.y, screenPos.z});
        }
        ESP::Players = move(newESP_Players);
        erase_if(ESP::Players, [&](const ESP::PlayerData &player) {
            if (!IsObjectAlive(player.PlayerIK)) return true;
            if (player.health <= 0) return true;
            return none_of(objects, objects + length, [&](void* object) {
                void* transform = Component_GetTransform(object);
                Vector3 playerPos = Transform_get_position(transform);
                Vector3 screenPos = Camera_WorldToViewportPoint(get_mainCamera(), playerPos);
                return screenPos.z >= 1.0f && player.position == playerPos;
            });
        });
    }

    void DrawEspPlayer(const ESP::PlayerData& player) {
        ImDrawList* background = ImGui::GetBackgroundDrawList();
        if (!background) return;
        const ImVec2 playerPos = ImVec2(glWidth * player.x, glHeight * (1.0f - player.y));
        if (ESP::Line) {
            switch (ESP::LinePos) {
                case 0:
                    background->AddLine(ImVec2(glWidth / 2, 0), playerPos, ImColor(ESP::LineColor.x, ESP::LineColor.y, ESP::LineColor.z, ESP::LineColor.w), ESP::LineSize);
                    break;
                case 1:
                    background->AddLine(ImVec2(glWidth / 2, glHeight / 2), playerPos, ImColor(ESP::LineColor.x, ESP::LineColor.y, ESP::LineColor.z, ESP::LineColor.w), ESP::LineSize);
                    break;
                case 2:
                    background->AddLine(ImVec2(glWidth / 2, glHeight), playerPos, ImColor(ESP::LineColor.x, ESP::LineColor.y, ESP::LineColor.z, ESP::LineColor.w), ESP::LineSize);
                    break;
            }
        }
    }

    void UpdateDraw() {
        if (!ESP::Enable) return;
        for (const ESP::PlayerData& player : ESP::Players) {
            DrawEspPlayer(player);
        }
    }
}

bool (*old_File_Exists)(Mono::String* mpath);
bool File_Exists(Mono::String* mpath) {
    string path = mpath->str();
    for (const string& s : fdetects) if (path == s) return false;
    #ifdef DEBUG_BUILD
    LOGD("fe: %s", path.c_str());
    #endif
    return old_File_Exists(mpath);
}

bool (*old_Directory_Exists)(Mono::String* mpath);
bool Directory_Exists(Mono::String* mpath) {
    string path = mpath->str();
    for (const string& s : fdetects) if (path == s) return false;
    #ifdef DEBUG_BUILD
    LOGD("de: %s", path.c_str());
    #endif
    return old_Directory_Exists(mpath);
}

void Hook_Photon_RPC(void* pview, Mono::String* methodName, int target, Il2CppArray* parameters) {
    #ifdef DEBUG_BUILD
    LOGD("RPC: %s - %d, p%d", methodName->str().c_str(), target, parameters->max_length);
    #endif
    Photon_RPC(pview, methodName, target, parameters);
}

bool govnoSolutions = false;
void* (*old_JNI_FindClass)(Mono::String* mname);
void* JNI_FindClass(Mono::String* mname) {
    string name = mname->str();
    void* result = old_JNI_FindClass(mname);
    if (name == _("com/example/madnessdetector/madness")) {
        govnoSolutions = true;
    }
    return result;
}

bool (*old_JNI_CallStaticBooleanMethod)(void* clazz, void* methodID, void *args);
bool JNI_CallStaticBooleanMethod(void* clazz, void* methodID, void *args) {
    if (govnoSolutions) {
        govnoSolutions = false;
        return false;
    }
    return old_JNI_CallStaticBooleanMethod(clazz, methodID, args);
}

int64_t (*old_FileInfo_Length)(void* FileInfo);
int64_t FileInfo_Length(void* FileInfo) {
    string p = (*(Mono::String**)((uintptr_t) FileInfo + _(0x88)))->str();
    if (p.ends_with(_("/libmain.so")))
        return 8588;
    return old_FileInfo_Length(FileInfo);
}

void (*old_SceneManager_Internal_SceneLoaded)(void* scene, int mode);
void SceneManager_Internal_SceneLoaded(void* scene, int mode) {
    bool oldd = ESP::Enable;
    ESP::Enable = false;
    ESP::Players.clear();
    old_SceneManager_Internal_SceneLoaded(scene, mode);
    ESP::Players.clear();
    ESP::Enable = oldd;
}

void (*old_SceneManager_Internal_SceneUnloaded)(void* scen);
void SceneManager_Internal_SceneUnloaded(void* scene) {
    bool oldd = ESP::Enable;
    ESP::Enable = false;
    ESP::Players.clear();
    old_SceneManager_Internal_SceneUnloaded(scene);
    ESP::Players.clear();
    ESP::Enable = oldd;
}

// void OnPhotonSerializeView(Quaternion currentRotation, PhotonStream stream, PhotonMessageInfo info) { }
void (*old_OnPhotonRotationControl)(void* instance, Quaternion currentRotation, void* stream, void* message);
void OnPhotonRotationControl(void* instance, Quaternion currentRotation, void* stream, void* message) {
    if (SpinBot) {
        float r = _(5.0);
        if (SpinBotDayn) { r = _(180.0); }
        currentRotation = Quaternion::FromEuler(getRandFloat(-24.0, 24.0), getRandFloat(_(-180.0), _(180.0)), r, true);
    }
    old_OnPhotonRotationControl(instance, currentRotation, stream, message);
}

// void OnPhotonSerializeView(Vector3 currentPosition, PhotonStream stream, PhotonMessageInfo info)
void (*old_OnPhotonPositionControl)(void* instance, Vector3 currentPosition, void* stream, void* message);
void OnPhotonPositionControl(void* instance, Vector3 currentPosition, void* stream, void* message) {
    if (Invisible)
        currentPosition = Vector3(_(109999999.0f), _(109999999.0f), _(-109999999.0f));
    old_OnPhotonPositionControl(instance, currentPosition, stream, message);
}

Mono::String* (*old_PlayerCanvas_CheckOnSymbols)(void*, Mono::String* msg);
Mono::String* PlayerCanvas_CheckOnSymbols(void* instance, Mono::String* msg) {
    if (ignoreChatRestrictions)
        return msg;
    return old_PlayerCanvas_CheckOnSymbols(instance, msg);
}

Mono::String* (*old_deviceUniqueIdentifier)();
Mono::String* deviceUniqueIdentifier() {
    if (SpoofDeviceID && FakeDeviceID != _("false"))
        return s2m(FakeDeviceID.c_str());
    return old_deviceUniqueIdentifier();
}

int CheckKey(string key) {
    vector<string> whiteList = {_("Moderator1"), _("YouTuber1"), _("Tester1"), _("Ads_Block")};
    vector<string> blackList = {_("BANNED"), _("AaA")};
    if ((FireRate || LegitFireRate) && (key == _("TimeRPG") || key == _("TimeFireFlare")
                                        || key == _("FireGrenadeRPC") || key == _("FirePoint")))
        return 3;
    if (VipSpoof) {
        whiteList.push_back(_("Vip_Forever"));
        whiteList.push_back(_("Vip_Account"));
    } else {
        blackList.push_back(_("Vip_Forever"));
        blackList.push_back(_("Vip_Account"));
    }
    if (AdminSpoof) {
        whiteList.push_back(_("Moderator"));
        whiteList.push_back(_("Moderatorrr"));
        whiteList.push_back(_("Tester"));
        whiteList.push_back(_("Tester_Account"));
        whiteList.push_back(_("YouTuber"));
        whiteList.push_back(_("GaTu"));
    } else {
        blackList.push_back(_("Moderator"));
        blackList.push_back(_("Moderatorrr"));
        blackList.push_back(_("Tester"));
        blackList.push_back(_("Tester_Account"));
        blackList.push_back(_("YouTuber"));
        blackList.push_back(_("GaTu"));
    }
    if (InAppSpoof) for (const string& s : inapplist) if (key == s) return 1;
    for (const string& s : whiteList) if (key == s) return 1;
    for (const string& s : blackList) if (key == s) return 2;
    #ifdef DEBUG_BUILD
    LOGD("hk: %s", key.c_str());
    #endif
    return 0;
}

bool (*old_OPHasKey)(Mono::String* keyMono);
bool OPHasKey(Mono::String* keyMono) {
    int r = CheckKey(keyMono->str());
    if (r == 1) return true;
    if (r == 2) return false;
    return old_OPHasKey(keyMono);
}

int (*old_OPGetInt)(Mono::String* keyMono, int defaultValue);
int OPGetInt(Mono::String* keyMono, int defaultValue) {
    int r = CheckKey(keyMono->str());
    if (r == 1) return 1;
    if (r == 2) return defaultValue;
    if (r == 3) return 0;
    return old_OPGetInt(keyMono, defaultValue);
}

bool (*old_OPGetBool)(Mono::String* keyMono, bool defaultValue);
bool OPGetBool(Mono::String* keyMono, bool defaultValue) {
    int r = CheckKey(keyMono->str());
    if (r == 1) return true;
    if (r == 2) return defaultValue;
    if (r == 3) return false;
    return old_OPGetBool(keyMono, defaultValue);
}

void (*old_MovementLogicRPC)(void*, Mono::Array<Il2CppObject*>* obj);
void MovementLogicRPC(void* instance, Mono::Array<Il2CppObject*>* obj) {
    static int cd = 0;
    if (!AntiKick) return old_MovementLogicRPC(instance, obj);
    int playerId = *(int32_t*)((char*)obj->GetData()[0] + sizeof(Il2CppObject));
    if (playerId == get_LocalActor()) {
        if (cd < static_cast<int>(time(nullptr))) {
            cd = static_cast<int>(time(nullptr)) + _(11);
            SendChatLocal(_("Someone tried to kick you"), _("#d41919"));
        }
    } else
        old_MovementLogicRPC(instance, obj);
}

void (*old_DesPlayObj)(int playerId, bool localOnly, bool isConnect, bool roomLobby);
void DesPlayObj(int playerId, bool localOnly, bool isConnect, bool roomLobby) {
    if (!AntiKick || playerId != get_LocalActor())
        old_DesPlayObj(playerId, localOnly, isConnect, roomLobby);
}

void* (*old_BuildManager_ReadyToSpawnObject)(void*);
void* BuildManager_ReadyToSpawnObject(void* instance) {
    if (ReachHack)
        *(bool *)((uintptr_t) instance + _(0x24)) = true;
    return old_BuildManager_ReadyToSpawnObject(instance);
}

void (*old_PlayerDetails_OnEnable)(void*);
void PlayerDetails_OnEnable(void* instance) {
    old_PlayerDetails_OnEnable(instance);
    void* player = *(void* *) ((uintptr_t) instance + _(0x10));
    if (PlayerInfoPlus && IsObjectAlive(player)) {
        int actor = *(int *)((uintptr_t) player + _(0xC));
        string nick = (*(Mono::String* *)((uintptr_t) player + _(0x14)))->str();
        piplayer = {instance, player, actor, nick};
    } else {
        piplayer = {nullptr, nullptr, 0, _("")};
    }
}

string getArgument(const string& input) {
    size_t spacePos = input.find(_(' '));
    if (spacePos == string::npos) {
        return _("");
    }
    return input.substr(spacePos + _(1));
}

string findCommand(const string& input) {
    if (input.empty() || input.substr(_(0), _(2)) != _("e!")) {
        return _("");
    }
    size_t spacePos = input.find(_(' '));
    if (spacePos == string::npos) {
        return input.substr(_(2));
    }
    return input.substr(_(2), spacePos - _(2));
}

void (*old_PlayerCanvas_EnterMessage)(void*, void* inputf);
void PlayerCanvas_EnterMessage(void* instance, void* inputf) {
    string msg = (*(Mono::String **)((uintptr_t) inputf + _(0x114)))->str();
    string cmd = findCommand(msg);
    if (ChatCommands && cmd != _("")) {
        string resp = _("Command not found.");
        if (cmd == _("help")) {
            resp = string(_("Chat commands list:\n\n"))
                    + _("e!help — показывает это сообщение.\n")
                    + _("e!hidemenu — скрывает меню.\n")
                    + _("e!showmenu — возвращает меню если вы его скрыли.\n")
                    + _("e!setname (name) — меняет твой ник.\n")
                    + _("e!setpass (pass) — меняет пароль на сервере.\n")
                    + _("e!setskin (id) — меняет твой скин игрока.\n")
                    + _("e!sethat (id) — меняет твою шляпу, для корректной работы надень любую шляпу до захода на сервер.\n")
                    + _("e!setbp (id) — меняет твой рюкзак, видно только тем кто перезайдет на сервер.\n")
                    + _("e!леснаголове — лес на голове, видно только тем кто был на сервере до активации.\n");
        }
        if (cmd == _("echo")) {
            resp = getArgument(msg);
        }
        if (cmd == _("hidemenu")) {
            if (hideMenu) {
                resp = _("Menu is already hidden. To show it, enter e!showmenu.");
            } else {
                resp = _("Menu has been hidden successfully.");
                hideMenu = true;
            }
        }
        if (cmd == _("showmenu")) {
            if (!hideMenu) {
                resp = _("Menu is already visible. To hide it, enter e!hidemenu.");
            } else {
                resp = _("Menu has been shown successfully.");
                hideMenu = false;
            }
        }
        if (cmd == _("setname")) {
            Photon_set_NickName(s2m(getArgument(msg).c_str()));
            resp = _("Nickname succefully changed.");
        }
        if (cmd == _("setpass")) {
            SetRoomProperty(_("p"), s2m(getArgument(msg).c_str()));
            resp = _("Server password succefully changed.");
        }
        if (cmd == _("setskin")) {
            int ID = stoi(getArgument(msg));
            SetPlayerSkin(get_LocalPlayer(), ID);
            resp = _("Player skin succefully changed.");
        }
        if (cmd == _("sethat")) {
            int ID = stoi(getArgument(msg));
            SetPlayerHatSkin(get_LocalPlayer(), ID);
            resp = _("Player hat succefully changed.");
        }
        if (cmd == _("setbp")) {
            int ID = stoi(getArgument(msg));
            SetPlayerBackpackSkin(get_LocalPlayer(), ID);
            resp = _("Player backpack succefully changed.");
        }
        if (cmd == _("леснаголове")) {
            for (int i = 1; i < _(255); i++) {
                SetPlayerHatSkin(get_LocalPlayer(), i);
            }
            resp = _("лес на голове");
        }
        SendChatLocal(resp, _("#7d94ff"));
        *(Mono::String **)((uintptr_t) inputf + _(0x114)) = s2m(_(""));
        return;
    }
    *(int *)((uintptr_t) instance + _(0x19C)) = 0;
    *(bool *)((uintptr_t) instance + _(0x198)) = true;
    old_PlayerCanvas_EnterMessage(instance, inputf);
}

void (*old_BaseManager_OnEvent)(void*, void* event);
void BaseManager_OnEvent(void* instance, void* event) {
    old_BaseManager_OnEvent(instance, event);
    if (instance) {
        if (RestrictsBypass) {
            Mono::Array<bool>* ar = *(Mono::Array<bool>* *) ((uintptr_t) instance + _(0xAC));
            bool* arr = ar->GetData();
            arr[0] = true; arr[1] = true;
            arr[2] = true; arr[3] = true;
            arr[4] = true; arr[5] = true;
            arr[6] = false;
            *(Mono::Array<bool>* *) ((uintptr_t) instance + _(0xAC)) = ar;
        }
    }
}

void (*old_OnWritePassword)(void*, void* roomInfo);
void OnWritePassword(void* instance, void* roomInfo) {
    void* props = Room_get_CustomProperties(roomInfo);
    Mono::String* pass = (Mono::String*)PhotonHashtable_getItem(props, (Il2CppObject*)s2m(_("p")));
    if (pass) {
        void* inputpass = *(void* *) ((uintptr_t) instance + _(0xC4));
        *(Mono::String* *) ((uintptr_t) inputpass + _(0x114)) = pass;
    }
    old_OnWritePassword(instance, roomInfo);
}

// InputField
void (*old_IFD_Update)(void*);
void IFD_Update(void* instance) {
    static const int max = _(16380);
    if (instance) {
        if (LongHack) {
            *(int *) ((uintptr_t) instance + _(0xDC)) = max;
        }
    }
    old_IFD_Update(instance);
}

// PlayerShooter
void (*old_PSR_Update)(void*);
void PSR_Update(void* instance) {
    if (instance) {
        uintptr_t WeaponData = *(uintptr_t *)((uintptr_t) instance + _(0x1C));
        if (FireRate) {
            *(float *) ((uintptr_t) instance + _(0x34)) = 20;
        }
        else if (LegitFireRate) {
            *(float *) ((uintptr_t) instance + _(0x34)) += LFR_Multiplier;
        }
        if (InfinityAmmo) {
            *(Crypto::Int3 *) (WeaponData + _(0x2C)) = *(Crypto::Int3 *) (WeaponData + _(0x1C));
        }
        if (NoScatter) {
            *(float *) (WeaponData + _(0x98)) = 0.0;
            *(float *) (WeaponData + _(0x9C)) = 0.0;
            *(float *) (WeaponData + _(0xA0)) = 0.0;
        }
        if (ShootFragments) {
            SetObscured(WeaponData + _(0xA4), FragmentsCount);
        }
        if (FastBullets) {
            SetObscured(WeaponData + _(0x54), 19999999.0f);
            SetObscured(WeaponData + _(0x6C), 19999999.0f);
        }
        if (FakeHostAll) {
            SetRoomProperty(_("h"), s2m(_("")));
            Mono::Array<void*>* players = get_OtherPlayers();
            if (players != nullptr) {
                int length = players->GetCapacity();
                void** objects = players->GetData();
                for (int x = 0; x < length; ++x) {
                    void* player = objects[x];
                    if (!player) continue;
                    SetPlayerProperty(player, _("a"), s2m(_("")));
                }
            }
            FakeHostAll = false;
        }
        if (CrashRoom && CanUse_CrashRoom) {
            void* room = get_CurrentRoom();
            if (room != nullptr) {
                void* props = Room_get_CustomProperties(room);
                uint32_t bibb = _(-2147483647);
                Il2CppObject* bib = il2cpp_value_box(il2cpp_class_from_name(il2cpp_get_corlib(), _("System"), _("Int32")), &bibb);
                vector<string> keys = {
                        _("a"), _("b"), _("c"), _("d"), _("e"), _("f"), _("g"), _("h"), _("i"), _("j"),
                        _("k"), _("l"), _("m"), _("n"), _("o"), _("p"), _("q"), _("r"), _("s"), _("t"),
                        _("u"), _("v"), _("w"), _("x"), _("y"), _("z"),
                        _("A"), _("B"), _("C"), _("D"), _("E"), _("F"), _("G"), _("H"), _("I"), _("J"),
                        _("K"), _("L"), _("M"), _("N"), _("O"), _("P"), _("Q"), _("R"), _("S"), _("T"),
                        _("U"), _("V"), _("W"), _("X"), _("Y"), _("Z"),
                        _("mI")
                };
                for (size_t i = 0; i < keys.size(); ++i) {
                    Dictionary_Add(props, s2m(keys[i].c_str()), bib);
                    PhotonHashtable_setItem(props, (Il2CppObject*)s2m(keys[i].c_str()), bib);
                }
                Room_set_CustomProperties(room, props, nullptr, nullptr);
            }
            CrashRoom = false;
        }
        if (BugAllPlayers) {
            Mono::Array<void*>* players = get_OtherPlayers();
            if (players != nullptr) {
                int length = players->GetCapacity();
                void** objects = players->GetData();
                for (int x = 0; x < length; ++x) {
                    void* player = objects[x];
                    if (!player) continue;
                    CrashPlayer(player);
                }
            }
            BugAllPlayers = false;
        }
    }
    old_PSR_Update(instance);
}

// PlayerCanvas
void (*old_PCS_Update)(void*);
void PCS_Update(void* instance) {
    if (instance) {
        pcs_instance = instance;
        ESP::Update();
    }
    old_PCS_Update(instance);
}

// PlayerNetwork
void (*old_PNK_Start)(void*);
void PNK_Start(void* instance) {
    string nasralbekk, newPlayID, newDeviceID;
    if (SpoofPlayerID) {
        newPlayID = randomPlayFabID();
        newDeviceID = randomAndroidID();
        nasralbekk = FakeDeviceID;
        FakeDeviceID = newDeviceID;
    }
    old_PNK_Start(instance);
    if (SpoofPlayerID) {
        SetPlayerProperty(get_LocalPlayer(), _("p"), s2m(newPlayID.c_str()));
        SetPlayerProperty(get_LocalPlayer(), _("a"), s2m(newDeviceID.c_str()));
    }
    if (RoleSpoof)
        SetPlayerRole(get_LocalPlayer(), PlayerRole);
    if (DeviceSpoof)
        SetPlayerDevice(get_LocalPlayer(), PlayerDevice);
    FakeDeviceID = nasralbekk;
}

// PlayerNetwork
void (*old_PNK_Update)(void*);
void PNK_Update(void* instance) {
    if (instance) {
        static auto cs_last = std::chrono::steady_clock::now();
        if (AutoSpamChat && std::chrono::duration<float>(std::chrono::steady_clock::now() - cs_last).count() >= AutoSpamChat_CD) {
            Mono::Array<void* *>* players = FindObjectsOfType(Type_GetType(s2m(_("PlayerNetwork"))));
            void*** objects = players->GetData();
            int length = players->GetCapacity();
            try {
                if (length < 1) throw 0;
                void *PlayerNetwork = objects[getRandInt(0, length)];
                if (!PlayerNetwork) throw 0;
                void *PhotonView = *(void **) ((uintptr_t) PlayerNetwork + _(0x58));
                if (!PhotonView) throw 0;
                int actorID = *(int *) ((uintptr_t) PlayerNetwork + _(0x74));
                if (actorID < 1 || actorID > _(255)) throw 0;
                PlayerSendChatMessage(PhotonView, actorID, SpamChatText);
                cs_last = std::chrono::steady_clock::now();
            } catch(...) {}
        }
        if (LagChatAll) {
            Mono::Array<void**>* players = FindObjectsOfType(Type_GetType(s2m(_("PlayerNetwork"))));
            void*** objects = players->GetData();
            int length = players->GetCapacity();
            for (int x = 0; x < length; ++x) {
                void* PlayerNetwork = objects[x];
                if (!PlayerNetwork) continue;
                void* PhotonView = *(void* *) ((uintptr_t) PlayerNetwork + _(0x58));
                if (!PhotonView) continue;
                int actorID = *(int *) ((uintptr_t) PlayerNetwork + _(0x74));
                if (actorID < 1 || actorID > _(255)) continue;
                PlayerSendChatMessage(PhotonView, actorID, _("t.me/epilogssb2 ") + getRandInvisibleString(_(400)), 1);
            }
        }
        if (KickAllChat) {
            Mono::Array<void**>* players = FindObjectsOfType(Type_GetType(s2m(_("PlayerNetwork"))));
            void*** objects = players->GetData();
            int length = players->GetCapacity();
            for (int x = 0; x < length; ++x) {
                void* PlayerNetwork = objects[x];
                if (!PlayerNetwork) continue;
                void* PhotonView = *(void* *) ((uintptr_t) PlayerNetwork + _(0x58));
                if (!PhotonView) continue;
                int actorID = *(int *) ((uintptr_t) PlayerNetwork + _(0x74));
                if (actorID < 1 || actorID > _(255)) continue;
                PlayerSendChatMessage(PhotonView, actorID, getRandInvisibleString(_(7000)), 1);
            }
        }
        if (FreezeAllProps || UnFreezeAllProps) {
            Mono::Array<void**>* props = FindObjectsOfType(Type_GetType(s2m(_("bl_BaseObject"))));
            int length = props->GetCapacity();
            void*** objects = props->GetData();
            bool freeze = FreezeAllProps;
            for (int x = 0; x < length; ++x) {
                void* prop = objects[x];
                if (!prop) continue;
                bool cached = Obscured::dBool(*(Obscured::Bool *) ((uintptr_t) prop + _(0xD4)));
                LOGD("uintptr_t: 0x%lx", (uintptr_t)prop);
                LOGD("%d - %d", *(int *) ((uintptr_t) prop + _(0xD4)), *(int *) ((uintptr_t) prop + _(0xD8)));
                if (cached) continue;
                void* rb = *(void* *) ((uintptr_t) prop + _(0x38));
                void* pv = MonoBehaviourPun_get_photonView(prop);
                if (!rb || !pv) continue;
                PhotonView_RequestOwnership(pv);
                *(bool *) ((uintptr_t) prop + _(0x35)) = freeze;
                Rigidbody_set_isKinematic(rb, freeze);
            }
            FreezeAllProps = false;
            UnFreezeAllProps = false;
        }
    }
    old_PNK_Update(instance);
}

// bl_MoveObject
void (*old_MOT_Update)(void*);
void MOT_Update(void* instance) {
    if (instance) {
        if (ReachHack)
            *(float *) ((uintptr_t) instance + _(0x64)) = 2147483647.0f;
        if (ReachHack)
            *(bool *)((uintptr_t) instance + _(0x130)) = false;
    }
    old_MOT_Update(instance);
}

// PlayerCharacterController
void (*old_PCC_FixedUpdate)(void*);
void PCC_FixedUpdate(void* instance) {
    static float orig_aspect;
    static bool FH_UnHook, AS_UnHook, SC_UnHook;
    static bool SH_UnHook, MG_UnHook, GH_UnHook;
    if (instance) {
        uintptr_t CharacterMovement = *(uintptr_t *) ((uintptr_t) instance + _(0x128));
        if (SpeedHack) {
            *(float *) (CharacterMovement + _(0x10)) = 2147483647.0;
            *(float *) (CharacterMovement + _(0x14)) = 2147483647.0;
            *(float *) (CharacterMovement + _(0x18)) = 2147483647.0;
            SetObscured((uintptr_t) instance + _(0x1F8), PlayerSpeed);
        } else if (SH_UnHook) {
            *(float *) (CharacterMovement + _(0x10)) = 20.0;
            *(float *) (CharacterMovement + _(0x14)) = 20.0;
            *(float *) (CharacterMovement + _(0x18)) = 20.0;
            SetObscured((uintptr_t) instance + _(0x1F8), 1.0f);
        }
        SH_UnHook = SpeedHack;
        if (MegaJump)
            *(Crypto::Float *) ((uintptr_t) instance + _(0x80)) = Crypto::nFloat(PlayerJump);
        else if (MG_UnHook)
            *(Crypto::Float *) ((uintptr_t) instance + _(0x80)) = Crypto::nFloat(1.6);
        MG_UnHook = MegaJump;
        if (GravityHack)
            *(Vector3 *) (CharacterMovement + _(0x20)) = Vector3(0.0, PlayerGravity, 0.0);
        else if (GH_UnHook)
            *(Vector3 *) (CharacterMovement + _(0x20)) = Vector3(0.0, _(-30.0), 0.0);
        GH_UnHook = GravityHack;
        if (StrafeHelper)
            *(float *) ((uintptr_t) instance + _(0x6C)) = 1.0;
        if (InfinityJump)
            *(Crypto::Int3 *) ((uintptr_t) instance + _(0x114)) = Crypto::nInt3(0);
        void* cam = get_mainCamera();
        if (FovHack) {
            FH_UnHook = true;
            Camera_set_fieldOfView(cam, PlayerFov);
        } else if (FH_UnHook) {
            FH_UnHook = false;
            PlayerFov = 60.0;
            Camera_set_fieldOfView(cam, PlayerFov);
        }
        if (ScreenRes) {
            AS_UnHook = true;
            if (!orig_aspect) orig_aspect = Camera_get_aspect(cam);
            Camera_set_aspect(cam, Rastyag);
        } else if (AS_UnHook) {
            AS_UnHook = false;
            Rastyag = orig_aspect;
            Camera_set_aspect(cam, orig_aspect);
        }
        if (SkyColor) {
            SC_UnHook = true;
            Camera_set_clearFlags(cam, 2);
            Camera_set_backgroundColor(cam, ColorVec4(SC_color));
        } else if (SC_UnHook) {
            SC_UnHook = false;
            Camera_set_clearFlags(cam, 1);
        }
    }
    old_PCC_FixedUpdate(instance);
}

// RTC_TankGunController
void (*old_TGC_Update)(void*);
void TGC_Update(void* instance) {
    static bool TH_UnHook;
    if (instance) {
        if (TankHack) {
            *(Crypto::Int *) ((uintptr_t) instance + _(0xEC)) = Crypto::nInt(getRandInt(1000, 9999));
            *(float *) ((uintptr_t) instance + _(0xFC)) = 20;
        } else if (TH_UnHook) {
            *(Crypto::Int *) ((uintptr_t) instance + _(0xEC)) = Crypto::nInt(100);
        }
        TH_UnHook = TankHack;
    }
    old_TGC_Update(instance);
}

// RobotController
void (*old_RBC_Update)(void*);
void RBC_Update(void* instance) {
    if (instance) {
        if (RobotHack) {
            *(float *) ((uintptr_t) instance + _(0x14)) = RobotSpeed;
            *(float *) ((uintptr_t) instance + _(0x20)) = RobotJump;
            *(float *) ((uintptr_t) instance + _(0x48)) = 0.0;
            *(float *) ((uintptr_t) instance + _(0x4C)) = 297.5;
            *(float *) ((uintptr_t) instance + _(0x54)) = 199999999.0;
            *(float *) ((uintptr_t) instance + _(0x58)) = 0.0;
        }
    }
    old_RBC_Update(instance);
}

// MaxEventExecutor
void (*old_MAX_Update)(void*);
void MAX_Update(void* instance) {
    static float curspeed;
    if (!GameSpeedHack) GameSpeed = 1.0f;
    if (GameSpeed != curspeed) {
        set_timeScale(GameSpeed);
        curspeed = GameSpeed;
    }
    if (piplayer.player) {
        if (!PlayerInfoPlus || !IsObjectAlive(piplayer.instance) || !IsObjectAlive(piplayer.player)
            || !Behaviour_isActiveAndEnabled(piplayer.instance))
            piplayer = {nullptr, nullptr, 0, _("")};
    }
}

Il2CppAssembly** curAssemblies;
uintptr_t FindMethod(const char* namespaze, const char* clazz, const char* name, int paramCount) {
    Il2CppAssembly** assemblies = curAssemblies;
    while (*assemblies) {
        Il2CppImage* image = il2cpp_assembly_get_image(*assemblies++);
        if (!image) continue;
        Il2CppClass* klass = il2cpp_class_from_name(image, namespaze, clazz);
        if (!klass) continue;
        void* iter = nullptr;
        MethodInfo* method;
        while ((method = il2cpp_class_get_methods(klass, &iter))) {
            if (!strcmp(method->name, name) && method->parameters_count == paramCount) {
                return (uintptr_t)method->methodPointer;
            }
        }
    }
    #ifdef DEBUG_BUILD
    LOGE("Failed to find: %s %s %s %d", namespaze, clazz, name, paramCount);
    #endif
    return 0;
}

Il2CppObject** DumpAssemblies(size_t* size) {
    goto start2;
    start:
    sleep(_(1));
    start2:
    Il2CppImage* corlib = il2cpp_get_corlib();
    if (!corlib) goto start;
    Il2CppClass* appDomainClass = il2cpp_class_from_name(corlib, _("System"), _("AppDomain"));
    if (!appDomainClass) goto start;
    MethodInfo* getCurrentDomain = il2cpp_class_get_method_from_name(appDomainClass, _("get_CurrentDomain"), 0);
    if (!getCurrentDomain) goto start;
    void* currentDomain = il2cpp_runtime_invoke(getCurrentDomain, nullptr, nullptr, nullptr);
    if (!currentDomain) goto start;
    MethodInfo* getAssemblies = il2cpp_class_get_method_from_name(appDomainClass, _("GetAssemblies"), 0);
    if (!getAssemblies) goto start;
    void* invok = il2cpp_runtime_invoke(getAssemblies, currentDomain, nullptr, nullptr);
    if (!invok) goto start;
    Il2CppArray* result = reinterpret_cast<Il2CppArray*>(invok);
    *size = result->max_length;
    if (*size < _(1)) goto start;
    Il2CppObject** objects = reinterpret_cast<Il2CppObject**>(reinterpret_cast<uintptr_t>(result) + sizeof(Il2CppArray));
    return objects;
}

Il2CppAssembly** ConvertAssemblies(Il2CppDomain* domain, Il2CppObject** assemblies, size_t count, size_t* outCount) {
    Il2CppAssembly** result = new Il2CppAssembly*[count];
    size_t found = 0;
    for (size_t i = 0; i < count; ++i) {
        Il2CppObject* massembly = assemblies[i];
        Il2CppClass* klass = il2cpp_object_get_class(massembly);
        MethodInfo* method = il2cpp_class_get_method_from_name(klass, _("GetSimpleName"), 0);
        string name = ((Mono::String*)il2cpp_runtime_invoke(method, massembly, nullptr, nullptr))->str();
        Il2CppAssembly* assembly = il2cpp_domain_assembly_open(domain, name.c_str());
        if (!assembly) continue;
        result[found++] = assembly;
    }
    *outCount = found;
    return result;
}

#define FMd(namespaze, clazz, name, paramCount) FindMethod(_(namespaze), _(clazz), _(name), _(paramCount))
void IntializeCheat() {
    size_t assembliesCount;
    size_t massembliesCount;
    Il2CppDomain* domain = il2cpp_domain_get();
    if (!cheatLoaded || cheatInit) return;
    Il2CppObject** massemblies = DumpAssemblies(&massembliesCount);
    Il2CppAssembly** assemblies = ConvertAssemblies(domain, massemblies, massembliesCount, &assembliesCount);
    if (assembliesCount != massembliesCount) return;
    curAssemblies = assemblies;
    cheatInitState += _("\nResources loaded!");
    cheatInitState += _("\nLoading offsets (1/5)...");
    uintptr_t GM1 = FMd("", "BaseHealth", "IIIIIIIIIIIIIIIII", 2);
    uintptr_t GM2 = FMd("", "BaseHealth", "llllllllllll2", 3);
    if (GM1 == GM2 || GM1 == 0 || GM2 == 0) {
        cheatInitState += _("\nInit failed!");
        cheatInitState += _("\nPlease restart game and try again.");
        return;
    }
    uintptr_t CarGM = FMd("", "Transport", "RPCTakeDamage", 2);
    uintptr_t disrpg = FMd("", "PlayerShooter", "FireBazooka", 2);
    uintptr_t disgren = FMd("", "PlayerShooter", "FireGrenadeRPC", 2);
    uintptr_t disothr = FMd("", "bl_ExplodableCustomItem", "OnExlodeStart", 0);
    uintptr_t cgveh = FMd("", "bl_VehicleObject", "CanGet", 1);
    HexPatches.GodMode1 = CreateHexPatch(GM1, RET);
    HexPatches.GodMode2 = CreateHexPatch(GM2, RET);
    HexPatches.CarGodMode = CreateHexPatch(CarGM, RET);
    HexPatches.DisableRPG = CreateHexPatch(disrpg, RET);
    HexPatches.DisableGren = CreateHexPatch(disgren, RET);
    HexPatches.DisableExProps = CreateHexPatch(disothr, RET);
    HexPatches.CanGetVehicle = CreateHexPatch(cgveh, TRUE);
    cheatInitState += _("\nLoading offsets (2/5)...");
    uintptr_t actkbp = FMd("CodeStage.AntiCheat.Detectors", "ObscuredCheatingDetector", "get_ExistsAndIsRunning", 0);
    uintptr_t speedbp1 = FMd("CodeStage.AntiCheat.Detectors", "SpeedHackDetector", "Update", 0);
    uintptr_t speedbp2 = FMd("CodeStage.AntiCheat.Detectors", "SpeedHackDetector", ".ctor", 0);
    uintptr_t speedbp3 = FMd("CodeStage.AntiCheat.Detectors", "SpeedHackDetector", "OnApplicationPause", 1);
    uintptr_t actkrand0 = FMd("CodeStage.AntiCheat.Utils", "RandomUtils", "GenerateRandomString", 1);
    uintptr_t actkrand1 = FMd("CodeStage.AntiCheat.Utils", "RandomUtils", "GenerateByteKey", 0);
    uintptr_t actkrand2 = FMd("CodeStage.AntiCheat.Utils", "RandomUtils", "GenerateSByteKey", 0);
    uintptr_t actkrand3 = FMd("CodeStage.AntiCheat.Utils", "RandomUtils", "GenerateCharKey", 0);
    uintptr_t actkrand4 = FMd("CodeStage.AntiCheat.Utils", "RandomUtils", "GenerateShortKey", 0);
    uintptr_t actkrand5 = FMd("CodeStage.AntiCheat.Utils", "RandomUtils", "GenerateUShortKey", 0);
    uintptr_t actkrand6 = FMd("CodeStage.AntiCheat.Utils", "RandomUtils", "GenerateIntKey", 0);
    uintptr_t actkrand7 = FMd("CodeStage.AntiCheat.Utils", "RandomUtils", "GenerateUIntKey", 0);
    uintptr_t actkrand8 = FMd("CodeStage.AntiCheat.Utils", "RandomUtils", "GenerateLongKey", 0);
    uintptr_t actkrand9 = FMd("CodeStage.AntiCheat.Utils", "RandomUtils", "GenerateULongKey", 0);
    uintptr_t anal_start = FMd("", "AnalyticsManager", "Start", 0);
    uintptr_t anal_awake = FMd("", "AnalyticsManager", "Awake", 0);
    uintptr_t anal_update = FMd("", "AnalyticsManager", "Update", 0);
    uintptr_t anal_log1 = FMd("Firebase.Analytics", "FirebaseAnalytics", "LogEvent", 1);
    uintptr_t anal_log2 = FMd("Firebase.Analytics", "FirebaseAnalytics", "LogEvent", 2);
    uintptr_t hachevent = FMd("", "bl_SpeedKcah", "OnEventKcah", 0);
    uintptr_t canspawn1 = FMd("", "bl_BuildManager", "canspawn", 2);
    uintptr_t canspawn2 = FMd("", "bl_BuildManager", "IsCheckSpawnVehicle", 2);
    uintptr_t nosavemap = FMd("", "bl_SaveManager", "IsNoCanSaveMap", 0);
    uintptr_t PunAntiKick1 = FMd("Photon.Pun", "PhotonNetwork", "LeaveRoom", 1);
    uintptr_t PunAntiKick2 = FMd("Photon.Pun", "PhotonNetwork", "ConnectToRoom", 1);
    uintptr_t NoAFK = FMd("MaddnessGames.UI", "AFK", "Update", 0);
    uintptr_t NoADs1 = FMd("ApplovinMaxSDK", "ApplovinMaxManager", "OnRewardedVideoLoaded", 0);
    uintptr_t NoADs2 = FMd("", "bl_MainMenuUI", "OnLoadRewarderVideo", 0);
    uintptr_t CheckOnUse = FMd("", "bl_ServerInfoUI", "CheckOnUse", 0);
    if (PunAntiKick1 == PunAntiKick2 || actkbp == 0 || PunAntiKick1 == 0 || hachevent == 0) {
        cheatInitState += _("\nInit failed!");
        cheatInitState += _("\nPlease restart game and try again.");
        return;
    }
    HexPatch(actkbp, FALSE);
    HexPatch(speedbp1, RET);
    HexPatch(speedbp2, RET);
    HexPatch(speedbp3, RET);
    HexPatch(actkrand0, FALSE);
    HexPatch(actkrand1, FALSE);
    HexPatch(actkrand2, FALSE);
    HexPatch(actkrand3, FALSE);
    HexPatch(actkrand4, FALSE);
    HexPatch(actkrand5, FALSE);
    HexPatch(actkrand6, FALSE);
    HexPatch(actkrand7, FALSE);
    HexPatch(actkrand8, FALSE);
    HexPatch(actkrand9, FALSE);
    HexPatch(anal_start, RET);
    HexPatch(anal_awake, RET);
    HexPatch(anal_update, RET);
    HexPatch(anal_log1, RET);
    HexPatch(anal_log2, RET);
    HexPatch(hachevent, RET);
    HexPatch(canspawn1, TRUE);
    HexPatch(canspawn2, TRUE);
    HexPatch(nosavemap, FALSE);
    HexPatch(PunAntiKick1, FALSE);
    HexPatch(PunAntiKick2, FALSE);
    HexPatch(NoAFK, RET);
    HexPatch(NoADs1, RET);
    HexPatch(NoADs2, RET);
    HexPatch(CheckOnUse, TRUE);
    cheatInitState += _("\nLoading offsets (3/5)...");
    uintptr_t chatmsg = FMd("", "bl_PlayerCanvas", "ChatMessage", 3);
    uintptr_t get_LP = FMd("Photon.Pun", "PhotonNetwork", "get_LocalPlayer", 0);
    uintptr_t get_CR = FMd("Photon.Pun", "PhotonNetwork", "get_CurrentRoom", 0);
    uintptr_t get_OP = FMd("Photon.Pun", "PhotonNetwork", "get_PlayerListOthers", 0);
    uintptr_t get_PV = FMd("Photon.Pun", "PhotonNetwork", "get_PhotonViews", 0);
    uintptr_t set_NN = FMd("Photon.Pun", "PhotonNetwork", "set_NickName", 1);
    uintptr_t pvro = FMd("Photon.Pun", "PhotonView", "RequestOwnership", 0);
    uintptr_t raiss = FMd("Photon.Realtime", "LoadBalancingClient", "OpRaiseEvent", 4);
    uintptr_t set_RV = FMd("Photon.Realtime", "Room", "set_IsVisible", 1);
    uintptr_t set_RO = FMd("Photon.Realtime", "Room", "set_IsOpen", 1);
    uintptr_t get_RCP = FMd("Photon.Realtime", "RoomInfo", "get_CustomProperties", 0);
    uintptr_t set_RCP = FMd("Photon.Realtime", "Room", "SetCustomProperties", 3);
    uintptr_t get_PCP = FMd("Photon.Realtime", "Player", "get_CustomProperties", 0);
    uintptr_t set_PCP = FMd("Photon.Realtime", "Player", "SetCustomProperties", 3);
    uintptr_t getHTI = FMd("ExitGames.Client.Photon", "Hashtable", "get_Item", 1);
    uintptr_t setHTI = FMd("ExitGames.Client.Photon", "Hashtable", "set_Item", 2);
    uintptr_t rbsetkin = FMd("UnityEngine", "Rigidbody", "set_isKinematic", 1);
    uintptr_t tranzgpos = FMd("UnityEngine", "Transform", "get_position", 0);
    uintptr_t typgtyp = FMd("System", "Type", "GetType", 1);
    uintptr_t compgt = FMd("UnityEngine", "Component", "get_transform", 0);
    uintptr_t getmc = FMd("UnityEngine", "Camera", "get_main", 0);
    uintptr_t getfov = FMd("UnityEngine", "Camera", "get_fieldOfView", 0);
    uintptr_t setfov = FMd("UnityEngine", "Camera", "set_fieldOfView", 1);
    uintptr_t setaspect = FMd("UnityEngine", "Camera", "set_aspect", 1);
    uintptr_t getaspect = FMd("UnityEngine", "Camera", "get_aspect", 0);
    uintptr_t setcflags = FMd("UnityEngine", "Camera", "set_clearFlags", 1);
    uintptr_t setbcolor = FMd("UnityEngine", "Camera", "set_backgroundColor", 1);
    uintptr_t w2vp = FMd("UnityEngine", "Camera", "WorldToViewportPoint", 1);
    uintptr_t set_TS = FMd("UnityEngine", "Time", "set_timeScale", 1);
    uintptr_t biaae = FMd("UnityEngine", "Behaviour", "get_isActiveAndEnabled", 0);
    uintptr_t mbpgpv = FMd("Photon.Pun", "MonoBehaviourPun", "get_photonView", 0);
    uintptr_t fojotyp = FMd("UnityEngine", "Object", "FindObjectsOfType", 1);
    o2m(ChatMessage, chatmsg);
    o2m(get_LocalPlayer, get_LP);
    o2m(get_CurrentRoom, get_CR);
    o2m(get_OtherPlayers, get_OP);
    o2m(get_PhotonViews, get_PV);
    o2m(Photon_set_NickName, set_NN);
    o2m(PhotonView_RequestOwnership, pvro);
    o2m(OpRaiseEvent, raiss);
    o2m(Room_SetVisible, set_RV);
    o2m(Room_SetOpen, set_RO);
    o2m(Room_get_CustomProperties, get_RCP);
    o2m(Room_set_CustomProperties, set_RCP);
    o2m(Player_get_CustomProperties, get_PCP);
    o2m(Player_set_CustomProperties, set_PCP);
    o2m(PhotonHashtable_getItem, getHTI);
    o2m(PhotonHashtable_setItem, setHTI);
    o2m(Rigidbody_set_isKinematic, rbsetkin);
    o2m(Transform_get_position, tranzgpos);
    o2m(Type_GetType, typgtyp);
    o2m(Component_GetTransform, compgt);
    o2m(get_mainCamera, getmc);
    o2m(Camera_get_fieldOfView, getfov);
    o2m(Camera_set_fieldOfView, setfov);
    o2m(Camera_set_aspect, setaspect);
    o2m(Camera_get_aspect, getaspect);
    o2m(Camera_set_clearFlags, setcflags);
    o2m(Camera_set_backgroundColor, setbcolor);
    o2m(Camera_WorldToViewportPoint, w2vp);
    o2m(set_timeScale, set_TS);
    o2m(Behaviour_isActiveAndEnabled, biaae);
    o2m(MonoBehaviourPun_get_photonView, mbpgpv);
    o2m(FindObjectsOfType, fojotyp);
    cheatInitState += _("\nLoading offsets (4/5)...");
    uintptr_t oscenlod = FMd("UnityEngine.SceneManagement", "SceneManager", "Internal_SceneLoaded", 2);
    uintptr_t oscenulod = FMd("UnityEngine.SceneManagement", "SceneManager", "Internal_SceneUnloaded", 1);
    uintptr_t chatcheck = FMd("", "bl_PlayerCanvas", "CheckOnSymbols", 1);
    uintptr_t AntiKick = FMd("", "BaseManager", "MovementLogicRPC", 1);
    //uintptr_t DPO = FMd("Photon.Pun", "PhotonNetwork", "JoinQuickToRoom", 4);
    uintptr_t PTPC = FMd("Photon.Pun", "PhotonTransformViewPositionControl", "OnPhotonSerializeView", 3);
    uintptr_t PTRC = FMd("Photon.Pun", "PhotonTransformViewRotationControl", "OnPhotonSerializeView", 3);
    uintptr_t OnWritePass = FMd("", "bl_CreateGame", "OnWritePassword", 1);
    uintptr_t bm_oe = FMd("", "BaseManager", "OnEvent", 1);
    uintptr_t entermsg = FMd("", "bl_PlayerCanvas", "EnterMessage", 1);
    uintptr_t rtsob = FMd("", "bl_BuildManager", "ReadyToSpawnObject", 0);
    uintptr_t uipdioe = FMd("", "UI_PlayerDetailsInfo", "OnEnable", 0);
    uintptr_t get_dUI = FMd("UnityEngine", "SystemInfo", "get_deviceUniqueIdentifier", 0);
    uintptr_t HasKey = FMd("CodeStage.AntiCheat.Storage", "ObscuredPrefs", "HasKey", 1);
    uintptr_t GetInt = FMd("CodeStage.AntiCheat.Storage", "ObscuredPrefs", "GetInt", 2);
    uintptr_t GetBool = FMd("CodeStage.AntiCheat.Storage", "ObscuredPrefs", "GetBool", 2);
    uintptr_t PSRupd = FMd("", "PlayerShooter", "Update", 0);
    uintptr_t PCSupd = FMd("", "bl_PlayerCanvas", "Update", 0);
    uintptr_t PNKsrt = FMd("", "PlayerNetwork", "Start", 0);
    uintptr_t PNKupd = FMd("", "PlayerNetwork", "Update", 0);
    uintptr_t MOTupd = FMd("", "bl_MoveObject", "Update", 0);
    uintptr_t PCCupd = FMd("", "PlayerCharacterController", "FixedUpdate", 0);
    uintptr_t TGCupd = FMd("", "RTC_TankGunController", "Update", 0);
    uintptr_t RBCupd = FMd("", "RobotController", "Update", 0);
    uintptr_t IFDupd = FMd("UnityEngine.UI", "InputField", "LateUpdate", 0);
    uintptr_t MAXupd = FMd("AppLovinMax.Internal", "MaxEventExecutor", "Update", 0);
    DHook(oscenlod, SceneManager_Internal_SceneLoaded, old_SceneManager_Internal_SceneLoaded);
    DHook(oscenulod, SceneManager_Internal_SceneUnloaded, old_SceneManager_Internal_SceneUnloaded);
    DHook(chatcheck, PlayerCanvas_CheckOnSymbols, old_PlayerCanvas_CheckOnSymbols);
    DHook(AntiKick, MovementLogicRPC, old_MovementLogicRPC);
    //DHook(DPO, DesPlayObj, old_DesPlayObj);
    DHook(PTPC, OnPhotonPositionControl, old_OnPhotonPositionControl);
    DHook(PTRC, OnPhotonRotationControl, old_OnPhotonRotationControl);
    DHook(OnWritePass, OnWritePassword, old_OnWritePassword);
    DHook(bm_oe, BaseManager_OnEvent, old_BaseManager_OnEvent);
    DHook(entermsg, PlayerCanvas_EnterMessage, old_PlayerCanvas_EnterMessage);
    DHook(rtsob, BuildManager_ReadyToSpawnObject, old_BuildManager_ReadyToSpawnObject);
    DHook(uipdioe, PlayerDetails_OnEnable, old_PlayerDetails_OnEnable);
    DHook(get_dUI, deviceUniqueIdentifier, old_deviceUniqueIdentifier);
    DHook(HasKey, OPHasKey, old_OPHasKey);
    DHook(GetInt, OPGetInt, old_OPGetInt);
    DHook(GetBool, OPGetBool, old_OPGetBool);
    HexPatch(PSRupd + _o("0x37C"), NOP);
    DHook(PSRupd, PSR_Update, old_PSR_Update);
    DHook(PCSupd, PCS_Update, old_PCS_Update);
    DHook(TGCupd, TGC_Update, old_TGC_Update);
    DHook(PNKsrt, PNK_Start, old_PNK_Start);
    DHook(PNKupd, PNK_Update, old_PNK_Update);
    DHook(MOTupd, MOT_Update, old_MOT_Update);
    DHook(PCCupd, PCC_FixedUpdate, old_PCC_FixedUpdate);
    DHook(RBCupd, RBC_Update, old_RBC_Update);
    DHook(IFDupd, IFD_Update, old_IFD_Update);
    DHook(MAXupd, MAX_Update, old_MAX_Update);
    cheatInit = _(true);
    cheatInitState = _("");
}

using usercfg_value = variant<bool*, int*, float*, string*>;

map<string, usercfg_value> usercfg_getmap() {
    map<string, usercfg_value> config;
    int index = _(0);
    auto GenerateKey = [](int idx) -> string {
        string key;
        idx++;
        while (idx > _(0)) {
            idx--;
            key = char(_('a') + (idx % _(26))) + key;
            idx /= _(26);
        }
        return key;
    };
    vector<usercfg_value> vars = {
            &GodMode, &CarGodMode, &NoScatter, &FastBullets, &InfinityAmmo, &FireRate, &LegitFireRate, &ShootFragments,
            &RestrictsBypass, &PrivateBypass, &TankHack, &RobotHack, &GameSpeedHack, &ReachHack,
            &DisableRPG, &DisableGren, &DisableExProps,
            &VipSpoof, &AdminSpoof, &SpoofDeviceID, &RoleSpoof, &DeviceSpoof, &SpoofPlayerID,
            &Invisible, &SpinBot, &SpinBotDayn, &SpeedHack, &MegaJump, &StrafeHelper, &InfinityJump, &GravityHack,
            &FovHack, &ScreenRes, &SkyColor, &SkyColorRGB, &SkyColorRGBSlow,
            &AntiKick, &PlayerInfoPlus, &InAppSpoof, &LongHack, &ChatCommands,
            &FragmentsCount, &PlayerRole, &PlayerDevice,
            &LFR_Multiplier, &RobotSpeed, &RobotJump, &GameSpeed,
            &PlayerFov, &Rastyag, &PlayerSpeed, &PlayerGravity, &PlayerJump,
            &SC_color.x, &SC_color.y, &SC_color.z, &SC_color.w,
            &ESP::Enable, &ESP::Line, &ESP::Box, &ESP::Box3D, &ESP::LinePos, &ESP::LineSize, &ESP::BoxSize,
            &ESP::LineColor.x, &ESP::LineColor.y, &ESP::LineColor.z, &ESP::LineColor.w,
            &ESP::BoxColor.x, &ESP::BoxColor.y, &ESP::BoxColor.z, &ESP::BoxColor.w,
            &ESP::Box3DColor.x, &ESP::Box3DColor.y, &ESP::Box3DColor.z, &ESP::Box3DColor.w,
            &AutoSpamChat, &SpamChatText, &chams_enable, &chams_mode,
            &chams_color.x, &chams_color.y, &chams_color.z, &chams_color.w,
            &chams_inwall.x, &chams_inwall.y, &chams_inwall.z, &chams_inwall.w
    };
    for (auto& var : vars)
        config[GenerateKey(index++)] = var;
    return config;
}

void SaveConfig() {
    const map<string, usercfg_value>& configMap = usercfg_getmap();
    string cfgPath = userCfg;
    size_t pos = cfgPath.find(_("&"));
    if (pos != string::npos)
        cfgPath.replace(pos, _(1), to_string(configInt));
    json configJson;
    for (const auto& [key, val] : configMap) {
        string keyCopy = key;
        std::visit([&configJson, keyCopy](auto* ptr) {
            configJson[keyCopy] = *ptr;
        }, val);
    }
    string configStr = configJson.dump();
    writeFile(cfgPath, configStr);
}

void LoadConfig() {
    const map<string, usercfg_value>& configMap = usercfg_getmap();
    string cfgPath = userCfg;
    size_t pos = cfgPath.find(_("&"));
    if (pos != string::npos)
        cfgPath.replace(pos, _(1), to_string(configInt));
    if (!isFileExists(cfgPath)) return;
    string fileContent = readFile(cfgPath);
    json configJson = json::parse(fileContent, nullptr, false);
    if (configJson.is_discarded() || configJson.is_null()) return;
    for (auto& [key, val] : configMap) {
        if (!configJson.contains(key)) continue;
        string keyCopy = key;
        std::visit([&configJson, keyCopy](auto* ptr) {
            using T = std::decay_t<decltype(*ptr)>;
            try {
                if constexpr (std::is_same_v<T, bool>)
                    *ptr = configJson[keyCopy].get<bool>();
                else if constexpr (std::is_same_v<T, int>)
                    *ptr = configJson[keyCopy].get<int>();
                else if constexpr (std::is_same_v<T, float>)
                    *ptr = configJson[keyCopy].get<float>();
                else if constexpr (std::is_same_v<T, string>)
                    *ptr = configJson[keyCopy].get<string>();
            } catch (...) {}
        }, val);
    }
}

void DrawColorEdit(const char* name, ImVec4& color, bool sameLine = _(true), float scale = _(0.12f)) {
    if (sameLine) ImGui::SameLine();
    ImGui::SetNextWindowSize(ImVec2((float)glWidth * scale, (float)glHeight * scale), ImGuiCond_Once);
    ImGui::ColorEdit4(name, (float*)&color, _(
            ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_NoInputs |
            ImGuiColorEditFlags_NoSidePreview |
            ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_AlphaPreview)
    );
}

void applyHexPatches() {
    static bool cGodMode = false;
    static bool cCarGodMode = false;
    static bool cFireRate = false;
    static bool cDisableRPG = false;
    static bool cDisableGren = false;
    static bool cDisableExProps = false;
    static bool cReachHack = false;
    if (!cheatInit) return;
    if (GodMode != cGodMode) {
        if (GodMode) {
            HexPatches.GodMode1.Modify();
            HexPatches.GodMode2.Modify();
        } else {
            HexPatches.GodMode1.Restore();
            HexPatches.GodMode2.Restore();
        }
        cGodMode = GodMode;
    }
    if (CarGodMode != cCarGodMode) {
        if (CarGodMode)
            HexPatches.CarGodMode.Modify();
        else
            HexPatches.CarGodMode.Restore();
        cCarGodMode = CarGodMode;
    }
    if ((FireRate || LegitFireRate) != cFireRate) {
        if (FireRate || LegitFireRate) {
            HexPatches.FixGrenades.Modify();
            HexPatches.FixRPG.Modify();
        } else {
            HexPatches.FixGrenades.Restore();
            HexPatches.FixRPG.Restore();
        }
        cFireRate = (FireRate || LegitFireRate);
    }
    if (cDisableRPG != DisableRPG) {
        if (DisableRPG)
            HexPatches.DisableRPG.Modify();
        else
            HexPatches.DisableRPG.Restore();
        cDisableRPG = DisableRPG;
    }
    if (cDisableGren != DisableGren) {
        if (DisableGren)
            HexPatches.DisableGren.Modify();
        else
            HexPatches.DisableGren.Restore();
        cDisableGren = DisableGren;
    }
    if (cDisableExProps != DisableExProps) {
        if (DisableExProps)
            HexPatches.DisableExProps.Modify();
        else
            HexPatches.DisableExProps.Restore();
        cDisableExProps = DisableExProps;
    }
    if (cReachHack != ReachHack) {
        if (ReachHack) {
            HexPatches.ReachHack.Modify();
            HexPatches.CanGetVehicle.Modify();
        } else {
            HexPatches.ReachHack.Restore();
            HexPatches.CanGetVehicle.Restore();
        }
        cReachHack = ReachHack;
    }
}

EGLBoolean (*old_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface);
EGLBoolean hook_eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
    static bool drawShadow = _(true);
    static float globalAlpha = _(1.0f);
    static int servergmode = _(0);
    static int prole, pdevice, pskin, phat, pbackpack;
    static RectangleShadowSettings shadowSettings;
    eglQuerySurface(dpy, surface, EGL_WIDTH, &glWidth);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &glHeight);
    applyHexPatches();
    if (SkyColorRGB) {
        if (SkyColorRGBSlow)
            RGB(SC_color, SC_state, 1);
        else
            RGB(SC_color, SC_state, 5);
    }
    if (!egl.setup) {
        #ifndef DEBUG_BUILD
        string uhwid = XOR(string(userHwid, _(64)), string(xorHwid, _(64)));
        #else
        string uhwid = GenHWID();
        #endif
        string chwid = GenHWID();
        float ebatt = _(1526165261532.343);
        ImGui::CreateContext();
        ImGuiIO &io = ImGui::GetIO();
        if (isFileExists(cheatDirectory + _("spoof_device_id"))) {
            string fff = readFile(cheatDirectory + _("spoof_device_id"));
            if (fff.size() > 16 && fff.size() < 64) {
                FakeDeviceID = fff;
                SpoofDeviceID = _(true);
            }
        } else {
            writeFile(cheatDirectory + _("spoof_device_id"), _("false"));
        }
        if (uhwid.size() == _(64)) {
            if (uhwid == GenHWID())
                io.DisplaySize = ImVec2(glWidth, glHeight);
            ImGui_ImplOpenGL3_Init(_("#version 300 es"));
            ImGui_ImplAndroid_Init(_(nullptr));
        }
        ImGui::StyleColorsDark();
        ImFontConfig font_cfg;
        font_cfg.SizePixels = _(22.0f);
        io.Fonts->AddFontFromMemoryTTF(const_cast<uint8_t*>(Roboto_Regular), sizeof(Roboto_Regular), _(22.0f), &font_cfg, io.Fonts->GetGlyphRangesCyrillic());
        float iconFontSize = _(23.0f);
        static constexpr ImWchar iconsRanges[] = {ICON_MIN_FA, ICON_MAX_16_FA, 0};
        ImFontConfig iconsConfig;
        iconsConfig.SizePixels = _(22.0f);
        iconsConfig.GlyphMinAdvanceX = iconFontSize;
        iconsConfig.MergeMode = true;
        if (io.DisplaySize.x == glWidth)
            ebatt = _(4.643354);
        ImFont* uved_font = io.Fonts->AddFontFromMemoryCompressedTTF(fa_solid_900_compressed_data, fa_solid_900_compressed_size, iconFontSize, &iconsConfig, iconsRanges);
        io.ConfigWindowsMoveFromTitleBarOnly = _(false);
        GetStyle().ScaleAllSizes(ebatt);
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = _(12.0f);
        style.ChildRounding = _(12.0f);
        style.PopupRounding = _(12.0f);
        style.FrameRounding = _(6.0f);
        style.GrabRounding = _(6.0f);
        style.FrameBorderSize = _(1.0f);
        style.WindowPadding = ImVec2(_(0), _(0));
        #ifndef DEBUG_BUILD
        bool fl = chwid == XOR(string(userHwid, _(64)), string(xorHwid, _(64)));
        #else
        bool fl = true;
        #endif
        shadowSettings.sigma = _(10);
        shadowSettings.padding = ImVec2(_(3.0f), _(3.0f));
        shadowSettings.rectPos = shadowSettings.padding;
        shadowSettings.rings = _(4);
        shadowSettings.spacingBetweenRings = _(3);
        shadowSettings.samplesPerCornerSide = _(3);
        shadowSettings.spacingBetweenSamples = _(15);
        shadowSettings.shadowSize = ImVec2(_(0), _(0));
        cheatInit = !fl;
        hideMenu = !fl;
        egl.setup = _(true);
    }
    if (hideMenu || !cheatLoaded) return old_eglSwapBuffers(dpy, surface);
    ImGuiIO &io = ImGui::GetIO();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame(glWidth, glHeight);
    ImGui::NewFrame();
    ImGui::SetNextWindowSize(ImVec2(_(1050), _(555)), ImGuiCond_Once);
    ImGui::GetStyle().Alpha = globalAlpha;
    shadowSettings.shadowColor = ImColor(0.0f, 0.733f, 0.831f, globalAlpha);
    char buf[_(128)];
    sprintf(buf, _("Epilog Cheat v3.0.7 by id9909 | %.0f FPS | t.me/epilogssb2###200iq_moment"), io.Framerate, ImGui::GetFrameCount());
    ImGui::Begin(buf, nullptr, ImGuiWindowFlags_NoScrollbar);
    #ifdef DEBUG_BUILD
    if (imguiDebug) ImGui::ShowDemoWindow(&imguiDebug);
    #endif
    if (PlayerInfoPlus && (piplayer.player && piplayer.actor > 0)) {
        ImVec2 sz = ImGui::GetIO().DisplaySize;
        ImGui::SetNextWindowPos({sz.x * 0.5f - _(480), sz.y * 0.5f - _(340)}, ImGuiCond_Once);
        ImGui::SetNextWindowSize(ImVec2(_(365), _(495)), ImGuiCond_Once);
        ImGui::PushStyleColor(_(ImGuiCol_WindowBg), IM_COL32(30, 30, 30, 200));
        ImGui::Begin(_("PlayerInfo+"));
        ImGui::Text(_("Actor: %d"), piplayer.actor);
        ImGui::PushStyleVar(_(ImGuiStyleVar_ItemSpacing), ImVec2(0, 0));
        ImGui::Text(_("Role:"));
        ImGui::PopStyleVar();
        ImGui::Combo(_("###r"), &prole, playerRoles.data(), playerRoles.size());
        ImGui::PushStyleVar(_(ImGuiStyleVar_ItemSpacing), ImVec2(0, 0));
        ImGui::Text(_("Device:"));
        ImGui::PopStyleVar();
        ImGui::Combo(_("###d"), &pdevice, playerDevices.data(), playerDevices.size());
        ImGui::PushStyleVar(_(ImGuiStyleVar_ItemSpacing), ImVec2(0, 0));
        ImGui::Text(_("Skin:"));
        ImGui::PopStyleVar();
        ImGui::SliderInt(_("###psk"), &pskin, _(0), _(370));
        ImGui::PushStyleVar(_(ImGuiStyleVar_ItemSpacing), ImVec2(0, 0));
        ImGui::Text(_("Hat:"));
        ImGui::PopStyleVar();
        ImGui::SliderInt(_("###hsk"), &phat, _(0), _(120));
        ImGui::PushStyleVar(_(ImGuiStyleVar_ItemSpacing), ImVec2(0, 0));
        ImGui::Text(_("Backpack:"));
        ImGui::PopStyleVar();
        ImGui::SliderInt(_("###bsk"), &pbackpack, _(0), _(100));
        ImGui::PushStyleVar(_(ImGuiStyleVar_ItemSpacing), ImVec2(0, 0));
        if (ImGui::Button(_("Set Host"))) {
            SetNewHostPlayer(piplayer.player);
        }
        ImGui::SameLine(0.0f, 3.0f);
        if (ImGui::Button(_("Crash"))) {
            CrashPlayer(piplayer.player);
        }
        if (ImGui::Button(_("Set Skin"))) {
            SetPlayerSkin(piplayer.player, pskin);
        }
        if (ImGui::Button(_("Set Hat"))) {
            SetPlayerHatSkin(piplayer.player, phat);
        }
        ImGui::SameLine(0.0f, 3.0f);
        if (ImGui::Button(_("Set Backpack"))) {
            SetPlayerBackpackSkin(piplayer.player, pbackpack);
        }
        if (ImGui::Button(_("Set Role"))) {
            SetPlayerRole(piplayer.player, prole);
        }
        ImGui::SameLine(0.0f, 3.0f);
        if (ImGui::Button(_("Set Device"))) {
            SetPlayerDevice(piplayer.player, pdevice);
        }
        if (ImGui::Button(_("Open Transport"))) {
            SetPlayerTranportOpen(piplayer.player, true);
        }
        ImGui::SameLine(0.0f, 3.0f);
        if (ImGui::Button(_("Close Transport"))) {
            SetPlayerTranportOpen(piplayer.player, false);
        }
        ImGui::PopStyleVar();
        ImGui::End();
        ImGui::PopStyleColor();
    }
    shadowSettings.rectSize = ImVec2(ImGui::GetWindowSize().x - 5, ImGui::GetWindowSize().y - 5);
    if (drawShadow) drawRectangleShadowVerticesAdaptive(shadowSettings);
    if (!cheatInit) {
        ImGui::Columns(_(2));
        ImGui::SetColumnOffset(_(1), _(-1));
        ImGui::NextColumn();
        if (cheatInitState.empty()) {
            ImGui::Dummy(ImVec2(0, 5));
            float availableWidth = ImGui::GetContentRegionAvail().x;
            ImGui::SetCursorPosX((availableWidth - _(200)) * 0.5f);
            if (ImGui::Button(_("Intialize cheat"))) {
                std::thread(IntializeCheat).detach();
                cheatInitState += _("Loading resources...");
            }
        } else {
            ImGui::Text(cheatInitState.c_str());
        }
    } else {
        ESP::UpdateDraw();
        ImGui::Dummy(ImVec2(0, _(5)));
        ImGui::Columns(2);
        ImGui::SetColumnOffset(1, _(165));
        if (ImGui::Button(_("MAIN"), ImVec2(_(100), _(45)))) { tab = _(1); }
        if (ImGui::Button(_("MISC"), ImVec2(_(100), _(45)))) { tab = _(2); }
        if (ImGui::Button(_("PLAYER"), ImVec2(_(100), _(45)))) { tab = _(3); }
        if (ImGui::Button(_("VISUAL"), ImVec2(_(100), _(45)))) { tab = _(4); }
        if (ImGui::Button(_("ROOM"), ImVec2(_(100), _(45)))) { tab = _(5); }
        if (ImGui::Button(_("CFG"), ImVec2(_(100), _(45)))) { tab = _(1111); }
        ImGui::NextColumn();
        ImGui::BeginChild(_("GayRegion"), ImVec2(-1, -1), false,
                   _(ImGuiWindowFlags_AlwaysVerticalScrollbar | ImGuiWindowFlags_NoBackground |
                     ImGuiWindowFlags_NoDecoration));
        if (tab == _(1)) {
            ImGui::Checkbox(_("GodMode"), &GodMode);
            ImGui::Checkbox(_("Car GodMode"), &CarGodMode);
            ImGui::Checkbox(_("No Scatter"), &NoScatter);
            ImGui::Checkbox(_("Fast Bullets"), &FastBullets);
            ImGui::Checkbox(_("Infinity Ammo"), &InfinityAmmo);
            ImGui::Checkbox(_("Fire Rate"), &FireRate);
            ImGui::Checkbox(_("Legit Fire Rate"), &LegitFireRate);
            if (LegitFireRate)
                ImGui::SliderFloat(_("Multiplier"), &LFR_Multiplier, _(0.001), _(0.999));
            ImGui::Checkbox(_("Shoot Fragments"), &ShootFragments);
            if (ShootFragments)
                ImGui::SliderInt(_("###sfc"), &FragmentsCount, _(1), _(300));
        }
        if (tab == _(2)) {
            ImGui::Checkbox(_("InApp Spoof"), &InAppSpoof);
            ImGui::Checkbox(_("VIP Spoof"), &VipSpoof);
            ImGui::Checkbox(_("Admin Spoof"), &AdminSpoof);
            ImGui::Checkbox(_("PlayFab ID Spoof"), &SpoofPlayerID);
            ImGui::Checkbox(_("PlayerInfo+"), &PlayerInfoPlus);
            ImGui::Checkbox(_("Anti Kick"), &AntiKick);
            ImGui::Checkbox(_("Restricts Bypass"), &RestrictsBypass);
            //ImGui::Checkbox(_("Private Bypass"), &PrivateBypass);
            ImGui::Checkbox(_("Role Spoof"), &RoleSpoof);
            if (RoleSpoof)
                ImGui::Combo(_("###rs"), &PlayerRole, playerRoles.data(), playerRoles.size());
            ImGui::Checkbox(_("Device Spoof"), &DeviceSpoof);
            if (DeviceSpoof)
                ImGui::Combo(_("###ds"), &PlayerDevice, playerDevices.data(), playerDevices.size());
            ImGui::Checkbox(_("Disable RPG"), &DisableRPG);
            ImGui::Checkbox(_("Disable Grenades"), &DisableGren);
            ImGui::Checkbox(_("Disable Explosive Props"), &DisableExProps);
            ImGui::Checkbox(_("Tank Hack"), &TankHack);
            ImGui::Checkbox(_("Robot Hack"), &RobotHack);
            if (RobotHack) {
                ImGui::SliderFloat(_("Speed"), &RobotSpeed, _(1.0), _(100.0));
                ImGui::SliderFloat(_("Jump"), &RobotJump, _(1.0), _(100.0));
            }
            ImGui::Checkbox(_("Input Long Hack"), &LongHack);
            ImGui::Checkbox(_("Game Speed Hack"), &GameSpeedHack);
            if (GameSpeedHack)
                ImGui::SliderFloat(_("###gsd"), &GameSpeed, _(0.001), _(25.0));
        }
        if (tab == _(3)) {
            ImGui::Checkbox(_("Spin bot"), &SpinBot);
            if (SpinBot)
                ImGui::Checkbox(_("Upside Down"), &SpinBotDayn);
            ImGui::Checkbox(_("Invisible"), &Invisible);
            ImGui::Checkbox(_("PhysGun Hack"), &ReachHack);
            ImGui::Checkbox(_("Speed Hack"), &SpeedHack);
            if (SpeedHack)
                ImGui::SliderFloat(_("###spd"), &PlayerSpeed, _(0.0), _(65.0));
            ImGui::Checkbox(_("Mega Jump"), &MegaJump);
            if (MegaJump)
                ImGui::SliderFloat(_("###jpd"), &PlayerJump, _(0.001), _(350.0));
            ImGui::Checkbox(_("Gravity Hack"), &GravityHack);
            if (GravityHack)
                ImGui::SliderFloat(_("###grv"), &PlayerGravity, _(-120.0), _(80.0));
            ImGui::Checkbox(_("Strafe Helper"), &StrafeHelper);
            ImGui::Checkbox(_("Infinity Jump"), &InfinityJump);
        }
        if (tab == _(4)) {
            ImGui::Checkbox(_("Player FOV"), &FovHack);
            if (FovHack)
                ImGui::SliderFloat(_("###fow"), &PlayerFov, _(0.0), _(180.0));
            ImGui::Checkbox(_("Screen Resolution"), &ScreenRes);
            if (ScreenRes)
                ImGui::SliderFloat(_("###screz"), &Rastyag, _(0.001), _(18.0));
            ImGui::Checkbox(_("Sky Color"), &SkyColor);
            DrawColorEdit(_("###skc"), SC_color);
            if (SkyColor) {
                ImGui::Checkbox(_("Auto RGB"), &SkyColorRGB);
                ImGui::SameLine();
                ImGui::Checkbox(_("Slow RGB"), &SkyColorRGBSlow);
            }
            ImGui::Checkbox(_("ESP Player"), &ESP::Enable);
            if (ESP::Enable) {
                ImGui::Checkbox(_("ESP Line"), &ESP::Line);
                DrawColorEdit(_("###eln"), ESP::LineColor);
                ImGui::SliderFloat(_("Thickness###elt"), &ESP::LineSize, _(0.001), _(10.0));
                ImGui::Combo(_("Pos###els"), &ESP::LinePos, espLineStarts.data(), espLineStarts.size());
                //ImGui::Checkbox(_("ESP Box"), &ESP::Box);
                //ImGui::Checkbox(_("ESP Box 3D"), &ESP::Box3D);
            }
            ImGui::Checkbox(_("Chams"), &chams_enable);
            if (chams_enable) {
                ImGui::Combo(_("Mode###chm"), &chams_mode, chamsModes.data(), chamsModes.size());
                DrawColorEdit(_("###chc"), chams_color, _(false));
                ImGui::SameLine();
                ImGui::Text(_("Color"));
                DrawColorEdit(_("###chcw"), chams_inwall, _(false));
                ImGui::SameLine();
                ImGui::Text(_("InWall Color"));
            }
        }
        if (tab == _(5)) {
            static bool StealHost;
            void* room = get_CurrentRoom();
            if (room) {
                ImGui::Checkbox(_("Steal Host"), &StealHost);
                ImGui::Checkbox(_("Fake Host All"), &FakeHostAll);
                if (CanUse_CrashRoom)
                    ImGui::Checkbox(_("Crash Room"), &CrashRoom);
                ImGui::Checkbox(_("Freeze All Props"), &FreezeAllProps);
                ImGui::Checkbox(_("UnFreeze All Props"), &UnFreezeAllProps);
                ImGui::Checkbox(_("Bug All Players"), &BugAllPlayers);
                ImGui::Checkbox(_("Crash All Players"), &LagChatAll);
                ImGui::Checkbox(_("Kick All Players"), &KickAllChat);
                ImGui::Checkbox(_("Spam Chat"), &AutoSpamChat);
                ImGui::Text(_("Spam text: %s"), SpamChatText.c_str());
                ImGui::Text(_("Spam CD:"));
                ImGui::SliderFloat(_("###scd"), &AutoSpamChat_CD, _(0.005), _(5.0));
                float cl_size = ImGui::CalcItemWidth();
                ImGui::Combo(_("###gm"), &servergmode, serverGameModes.data(), serverGameModes.size());
                if (ImGui::Button(_("Set Mode"), ImVec2(cl_size, 0)))
                    SetRoomGameMode(servergmode);
                if (StealHost) {
                    SetNewHostPlayer(get_LocalPlayer());
                    StealHost = false;
                }
            } else {
                ImGui::Text(_("Join room to use this menu"));
            }
        }
        if (tab == _(1111)) {
            #ifdef DEBUG_BUILD
            ImGui::Text(_("Build: 1.9.01 debug-%d"), buildId);
            #else
            ImGui::Text(_("Build: 1.9.01 release-%d"), buildId);
            #endif
            ImGui::Text(_("Spoof ID: %s"), FakeDeviceID.c_str());
            ImGui::Checkbox(_("Chat Commands"), &ChatCommands);
            #ifdef DEBUG_BUILD
            ImGui::Checkbox(_("ImGui Debug"), &imguiDebug);
            #endif
            ImGui::Checkbox(_("Draw Shadow"), &drawShadow);
            ImGui::Text(_("Menu alpha:"));
            ImGui::SliderFloat(_("###af"), &globalAlpha, _(0.1f), _(1.0f));
            ImGui::Text(_("Select config number:"));
            ImGui::SliderInt(_("###configint"), &configInt, _(1), _(9));
            if (ImGui::Button(_("Save Config"))) {
                SaveConfig();
            }
            ImGui::SameLine();
            if (ImGui::Button(_("Load Config"))) {
                LoadConfig();
            }
        }
        ImGui::EndChild();
    }
    ImGui::End();
    ImGui::PopStyleVar();
    ImGui::EndFrame();
    ImGui::Render();
    glViewport(0, 0, io.DisplaySize.x, io.DisplaySize.y);
    ImGui_ImplOpenGL3_RenderDrawData(GetDrawData());
    return old_eglSwapBuffers(dpy, surface);
}

vector<int> chams_skinscount = {
        426, 786, 852, 882, 888, 894, 918, 924, 930, 936, 942, 948, 954, 960, 966, 981, 984, 996,
        1002, 1008, 1014, 1026, 1032, 1038, 1044, 1050, 1056, 1062, 1068, 1074, 1092, 1098, 1104,
        1116, 1122, 1134, 1137, 1143, 1146, 1152, 1158, 1164, 1194, 1203, 1206, 1218, 1224, 1230,
        1236, 1248, 1254, 1260, 1266, 1272, 1284, 1296, 1302, 1308, 1320, 1326, 1329, 1332, 1350,
        1362, 1365, 1374, 1383, 1392, 1404, 1422, 1428, 1434, 1452, 1464, 1482, 1488, 1494, 1500,
        1512, 1518, 1524, 1542, 1548, 1554, 1560, 1596, 1614, 1626, 1644, 1650, 1668, 1686, 1698,
        1704, 1716, 1722, 1728, 1752, 1770, 1794, 1806, 1812, 1842, 1866, 1926, 1932, 1962, 1974,
        2010, 2016, 2094, 2130, 2148, 2166, 2172, 2226, 2238, 2265, 2280, 2298, 2316, 2370, 2376,
        2379, 2394, 2406, 2448, 2460, 2487, 2526, 2532, 2544, 2658, 2712, 2742, 2748, 2766, 2790,
        2820, 2832, 2916, 2976, 3030, 3054, 3084, 3096, 3156, 3252, 3288, 3318, 3396, 3402, 3468,
        3498, 3522, 4038, 4314, 4344, 4584, 4920, 5022, 5406, 6174, 6498, 6852, 1020, 1938, 1386,
        1914, 2232
};
vector<int> chams_skinstextures = {
        1912, 1913, 1914, 1918, 1919, 1920, 1922, 1923, 1926, 1924, 1925, 1928, 1929, 1916, 1917,
        1966, 1967, 1988, 2
};
unordered_set<int> chams_skincountlist(chams_skinscount.begin(), chams_skinscount.end());
unordered_set<int> chams_skintexturelist(chams_skinstextures.begin(), chams_skinstextures.end());

void (*p_glGetIntegerv)(GLenum pname, GLint *data);
void (*p_glGetBooleanv)(GLenum pname, GLboolean *data);
void (*p_glDepthRangef)(GLfloat nearVal, GLfloat farVal);
void (*p_glBlendColor)(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
void (*p_glEnable)(GLenum cap);
void (*p_glLineWidth)(GLfloat width);
void (*p_glBlendFunc)(GLenum sfactor, GLenum dfactor);
void (*p_glDisable)(GLenum cap);
void (*p_glCullFace)(GLenum mode);
void (*p_glBlendEquation)(GLenum mode);
void (*p_glDepthMask)(GLboolean flag);

int (*old_glGetUniformLocation)(GLuint program, const char* name);
int hook_glGetUniformLocation(GLuint program, const char* name) {
    #ifdef DEBUG_BUILD
    bool isExist = false;
    string thisShader = {name};
    for (string shader : chams_shaders) {
        if (shader.c_str() == thisShader) isExist = true;
    }
    if (!isExist) chams_shaders.push_back({name});
    #endif
    return old_glGetUniformLocation(program, name);
}

GLuint chams_cShader, chams_cTexture, chams_cSize, chams_cStride;

void (*old_glUseProgram)(GLuint program);
void hook_glUseProgram(GLuint program) {
    chams_cShader = program;
    old_glUseProgram(program);
}

void (*old_glBindTexture)(GLenum target, GLuint texture);
void hook_glBindTexture(GLenum target, GLuint texture) {
    chams_cTexture = texture;
    old_glBindTexture(target, texture);
}

void (*old_glVertexAttribPointer)(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void* pointer);
void hook_glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void* pointer) {
    chams_cSize = size;
    chams_cStride = stride;
    old_glVertexAttribPointer(index, size, type, normalized, stride, pointer);
}

void (*old_glDrawElements)(GLenum mode, GLsizei count, GLenum type, const void* indices);
void hook_glDrawElements(GLenum mode, GLsizei count, GLenum type, const void* indices) {
    if (!chams_enable) return old_glDrawElements(mode, count, type, indices);
    if (chams_mode == 7 && count > 6) return old_glDrawElements(GL_LINES, count, type, indices);
    if (mode != 4 || type != 5123) return old_glDrawElements(mode, count, type, indices);
    //if (count > 800 && count < 10000) LOGD("%d", count);
    if (!chams_skincountlist.count(count)) return old_glDrawElements(mode, count, type, indices);
    unsigned char blend, depthTest;
    p_glGetBooleanv(GL_BLEND, &blend);
    if (blend) return old_glDrawElements(mode, count, type, indices);
    p_glGetBooleanv(GL_DEPTH_TEST, &depthTest);
    if (!depthTest) return old_glDrawElements(mode, count, type, indices);
    int currProgram;
    p_glGetIntegerv(GL_CURRENT_PROGRAM, &currProgram);
    int shader = old_glGetUniformLocation(currProgram, _("_LightColor0"));
    if (shader < 1) return old_glDrawElements(mode, count, type, indices);
    if (chams_cSize != 2) return old_glDrawElements(mode, count, type, indices);
    //LOGD("chams: c %d, s %d, t %d, ps %d, pd %d", count, chams_cShader, chams_cTexture, chams_cSize, chams_cStride);
    //if (chams_cShader != 39 && !chams_skintexturelist.count(chams_cTexture)) {
    //    if (chams_cTexture < 5000 || chams_cTexture > 5500)
    //        return old_glDrawElements(mode, count, type, indices);
    //}
    switch (chams_mode) {
        case 0:
            p_glDepthRangef(1, 0.5f);
            old_glDrawElements(mode, count, type, indices);
            break;
        case 1:
            old_glDrawElements(mode, count, type, indices);
            p_glDepthRangef(1, 0.5f);
            p_glBlendColor(chams_color.x, chams_color.y, chams_color.z, chams_color.w);
            p_glEnable(GL_BLEND);
            p_glBlendFunc(GL_ONE, GL_CONSTANT_COLOR);
            old_glDrawElements(mode, count, type, indices);
            break;
        case 2:
            old_glDrawElements(mode, count, type, indices);
            if (chams_color.w == 0.0f) {
                p_glDisable(GL_DEPTH_TEST);
                p_glDisable(GL_BLEND);
                p_glLineWidth(2.0f);
                old_glDrawElements(GL_LINES, count, type, indices);
                p_glEnable(GL_DEPTH_TEST);
                p_glEnable(GL_BLEND);
            } else {
                old_glDrawElements(mode, count, type, indices);
                p_glDisable(GL_DEPTH_TEST);
                p_glDepthMask(GL_FALSE);
                p_glEnable(GL_BLEND);
                p_glBlendColor(chams_color.x, chams_color.y, chams_color.z, chams_color.w);
                p_glBlendFunc(GL_CONSTANT_COLOR, GL_ONE_MINUS_SRC_COLOR);
                p_glLineWidth(1.5f);
                old_glDrawElements(GL_LINES, count, type, indices);
                p_glEnable(GL_DEPTH_TEST);
                p_glDepthMask(GL_TRUE);
            }
            break;
        case 3:
            old_glDrawElements(mode, count, type, indices);
            p_glDepthRangef(1, 0);
            p_glLineWidth(10);
            p_glEnable(GL_BLEND);
            p_glBlendFunc(GL_CONSTANT_COLOR, GL_CONSTANT_ALPHA);
            p_glBlendColor(0, 0, 0, 1);
            old_glDrawElements(mode, count, type, indices);
            p_glDepthRangef(1, 0.5f);
            p_glBlendColor(chams_color.x, chams_color.y, chams_color.z, chams_color.w);
            old_glDrawElements(GL_LINES, count, type, indices);
            break;
        case 4:
            p_glEnable(GL_BLEND);
            p_glBlendFunc(GL_CONSTANT_COLOR, GL_CONSTANT_ALPHA);
            p_glLineWidth(10);
            p_glBlendColor(chams_color.x, chams_color.y, chams_color.z, chams_color.w);
            p_glDepthRangef(0.5f, 1);
            old_glDrawElements(GL_LINES, count, type, indices);
            p_glBlendFunc(GL_ONE_MINUS_CONSTANT_COLOR, GL_ONE_MINUS_CONSTANT_ALPHA);
            p_glBlendColor(0, 0, 0, 1);
            p_glDepthRangef(1, 0.5f);
            old_glDrawElements(mode, count, type, indices);
            break;
        case 5:
            p_glDisable(GL_DEPTH_TEST);
            p_glEnable(GL_BLEND);
            p_glBlendFunc(GL_ONE, GL_CONSTANT_COLOR);
            p_glBlendColor(chams_inwall.x, chams_inwall.y, chams_inwall.z, chams_inwall.w);
            old_glDrawElements(mode, count, type, indices);
            p_glEnable(GL_DEPTH_TEST);
            p_glDepthRangef(0.5f, 1);
            p_glBlendColor(chams_color.x, chams_color.y, chams_color.z, chams_color.w);
            old_glDrawElements(mode, count, type, indices);
            break;
        case 6:
            p_glDisable(GL_DEPTH_TEST);
            p_glEnable(GL_BLEND);
            p_glBlendFunc(GL_ONE, GL_CONSTANT_COLOR);
            p_glBlendColor(chams_inwall.x, chams_inwall.y, chams_inwall.z, chams_inwall.w);
            old_glDrawElements(mode, count, type, indices);
            p_glEnable(GL_DEPTH_TEST);
            p_glDepthRangef(0.5f, 1);
            p_glBlendColor(chams_color.x, chams_color.y, chams_color.z, chams_color.w);
            p_glLineWidth(10);
            old_glDrawElements(GL_LINES, count, type, indices);
            p_glBlendFunc(GL_ONE_MINUS_CONSTANT_COLOR, GL_ONE_MINUS_CONSTANT_ALPHA);
            p_glDepthRangef(0.49f, 1);
            p_glBlendColor(0, 0, 0, 1);
            old_glDrawElements(mode, count, type, indices);
            break;
        default:
            return old_glDrawElements(mode, count, type, indices);
    }
    p_glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    p_glLineWidth(1);
    p_glBlendColor(0, 0, 0, 1);
    p_glDepthRangef(0, 1);
    p_glDisable(GL_BLEND);
}

int (*old_open)(const char *path, int flags, mode_t mode);
int hook_open(const char *path, int flags, mode_t mode) {
    string p = string(path);
    if (p.ends_with(_("/libmain.so"))) {
        string spoof = cheatDirectory + _("libmain.so");
        path = spoof.c_str();
    }
    return old_open(path, flags, mode);
}

FILE* (*old_fopen)(const char *path, const char *mode);
FILE* hook_fopen(const char *path, const char *mode) {
    string p = string(path);
    if (p.ends_with(_("/libmain.so"))) {
        string spoof = cheatDirectory + _("libmain.so");
        path = spoof.c_str();
    }
    return old_fopen(path, mode);
}

int (*old_stat)(const char *path, struct stat *buf);
int hook_stat(const char *path, struct stat *buf) {
    string p = string(path);
    int r = old_stat(path, buf);
    if (p.ends_with(_("/libmain.so"))) {
        struct stat _buf;
        string spoof = cheatDirectory + _("libmain.so");
        old_stat(spoof.c_str(), &_buf);
        buf->st_size = _buf.st_size;
        buf->st_mode = 0755;
        buf->st_uid = 1000;
        buf->st_gid = 1000;
    }
    return r;
}

void* hack_thread(void*) {
    void *sym_input = DobbySymbolResolver(_("/system/lib/libinput.so"), _("_ZN7android13InputConsumer21initializeMotionEventEPNS_11MotionEventEPKNS_12InputMessageE"));
    if (sym_input != nullptr) {
        int n = _(0);
        void* noob = _(nullptr);
        if (!noob) {
            #ifndef DEBUG_BUILD
            char prop_desc[PROP_VALUE_MAX];
            __system_property_get(_("ro.build.description"), prop_desc);
            char prop_finger[PROP_VALUE_MAX];
            __system_property_get(_("ro.system.build.fingerprint"), prop_finger);
            char prop_mac[PROP_VALUE_MAX];
            __system_property_get(_("ro.vm.host.mac"), prop_mac);
            char prop_device[PROP_VALUE_MAX];
            __system_property_get(_("ro.product.system.device"), prop_device);
            char prop_increm[PROP_VALUE_MAX];
            __system_property_get(_("ro.build.version.incremental"), prop_increm);
            char prop_platform[PROP_VALUE_MAX];
            __system_property_get(_("ro.board.platform"), prop_platform);
            char prop_serial[PROP_VALUE_MAX];
            __system_property_get(_("ro.boot.serialno"), prop_serial);
            string chwid = sha256(string(prop_desc) + prop_finger + prop_mac + prop_device + prop_increm + prop_platform + prop_serial);
            //sym_input = (!strcmp(prop_finger, prop_device) || !strcmp(chwid.c_str(), sha256(chwid).c_str())) ? noob : sym_input;
            string text = string(userHwid, _(64));
            string password = string(xorHwid, _(64));
            void* phahahaha = sym_input;
            size_t textLength = text.size();
            size_t passLength = password.size();
            for (auto& str : s_playerRoles) playerRoles.push_back(str.c_str());
            for (auto& str : s_playerDevices) playerDevices.push_back(str.c_str());
            for (auto& str : s_serverGameModes) serverGameModes.push_back(str.c_str());
            for (auto& str : s_espLineStarts) espLineStarts.push_back(str.c_str());
            for (auto& str : s_chamsModes) chamsModes.push_back(str.c_str());
            sym_input = noob;
            string uhwid(textLength, _('\0'));
            for (size_t i = _(0); i < textLength; ++i) {
                uint8_t key = password[i % passLength] ^ (i * _(31) + _(17));
                uhwid[i] = text[i] ^ key;
            }
            sym_input = (!chwid.empty() && uhwid == chwid && uhwid.size() == _(64)) ? phahahaha : noob;
            #else
            for (string& str : s_playerRoles) playerRoles.push_back(str.c_str());
            for (string& str : s_playerDevices) playerDevices.push_back(str.c_str());
            for (string& str : s_serverGameModes) serverGameModes.push_back(str.c_str());
            for (string& str : s_espLineStarts) espLineStarts.push_back(str.c_str());
            for (string& str : s_chamsModes) chamsModes.push_back(str.c_str());
            #endif
            DobbyHook(sym_input, (void*)hook_input, (void**)&old_input);
        }
    }
    DobbyHook(DobbySymbolResolver(_("libandroid.so"), _("ANativeWindow_getWidth")), (void*)hook_getWidth, (void**)&old_getWidth);
    DobbyHook(DobbySymbolResolver(_("libandroid.so"), _("ANativeWindow_getHeight")), (void*)hook_getHeight, (void**)&old_getHeight);
    DobbyHook(DobbySymbolResolver(_("libc.so"), _("open")), (void*)hook_open, (void**)&old_open);
    DobbyHook(DobbySymbolResolver(_("libc.so"), _("fopen")), (void*)hook_fopen, (void**)&old_fopen);
    DobbyHook(DobbySymbolResolver(_("libc.so"), _("stat")), (void*)hook_stat, (void**)&old_stat);
    ElfScanner il2cpp;
    do {
        il2cpp = ElfScanner::createWithPath(_("libil2cpp.so"));
    } while (!il2cpp.isValid() || !sym_input);
    uintptr_t il2cppBase = il2cpp.base();
    DobbyHook(DobbySymbolResolver(_("libunity.so"), _("eglSwapBuffers")), (void*)hook_eglSwapBuffers, (void**)&old_eglSwapBuffers);
    DobbyHook(DobbySymbolResolver(_("libGLESv2.so"), _("glGetUniformLocation")), (void*)hook_glGetUniformLocation, (void**)&old_glGetUniformLocation);
    DobbyHook(DobbySymbolResolver(_("libGLESv2.so"), _("glUseProgram")), (void*)hook_glUseProgram, (void**)&old_glUseProgram);
    DobbyHook(DobbySymbolResolver(_("libGLESv2.so"), _("glBindTexture")), (void*)hook_glBindTexture, (void**)&old_glBindTexture);
    DobbyHook(DobbySymbolResolver(_("libGLESv2.so"), _("glVertexAttribPointer")), (void*)hook_glVertexAttribPointer, (void**)&old_glVertexAttribPointer);
    DobbyHook(DobbySymbolResolver(_("libGLESv2.so"), _("glDrawElements")), (void*)hook_glDrawElements, (void**)&old_glDrawElements);
    p_glGetIntegerv = (void (*)(GLenum, GLint*))DobbySymbolResolver(_("libGLESv2.so"), _("glGetIntegerv"));
    p_glGetBooleanv = (void (*)(GLenum, GLboolean*))DobbySymbolResolver(_("libGLESv2.so"), _("glGetBooleanv"));
    p_glDepthRangef = (void (*)(GLfloat, GLfloat))DobbySymbolResolver(_("libGLESv2.so"), _("glDepthRangef"));
    p_glBlendColor = (void (*)(GLfloat, GLfloat, GLfloat, GLfloat))DobbySymbolResolver(_("libGLESv2.so"), _("glBlendColor"));
    p_glEnable = (void (*)(GLenum))DobbySymbolResolver(_("libGLESv2.so"), _("glEnable"));
    p_glLineWidth = (void (*)(GLfloat))DobbySymbolResolver(_("libGLESv2.so"), _("glLineWidth"));
    p_glBlendFunc = (void (*)(GLenum, GLenum))DobbySymbolResolver(_("libGLESv2.so"), _("glBlendFunc"));
    p_glDisable = (void (*)(GLenum))DobbySymbolResolver(_("libGLESv2.so"), _("glDisable"));
    p_glCullFace = (void (*)(GLenum))DobbySymbolResolver(_("libGLESv2.so"), _("glCullFace"));
    p_glBlendEquation = (void (*)(GLenum))DobbySymbolResolver(_("libGLESv2.so"), _("glBlendEquation"));
    p_glDepthMask = (void (*)(GLboolean))DobbySymbolResolver(_("libGLESv2.so"), _("glDepthMask"));
    LOAD_SYMBOL(il2cpp_domain_get);
    LOAD_SYMBOL(il2cpp_get_corlib);
    LOAD_SYMBOL(il2cpp_value_box);
    LOAD_SYMBOL(il2cpp_object_new);
    LOAD_SYMBOL(il2cpp_runtime_object_init);
    LOAD_SYMBOL(il2cpp_object_get_class);
    LOAD_SYMBOL(il2cpp_assembly_get_image);
    LOAD_SYMBOL(il2cpp_domain_assembly_open);
    LOAD_SYMBOL(il2cpp_class_from_name);
    LOAD_SYMBOL(il2cpp_class_get_methods);
    LOAD_SYMBOL(il2cpp_class_get_method_from_name);
    LOAD_SYMBOL(il2cpp_class_get_field_from_name);
    LOAD_SYMBOL(il2cpp_runtime_invoke);
    LOAD_SYMBOL(il2cpp_field_set_value);
    LOAD_SYMBOL(il2cpp_field_static_get_value);
    LOAD_SYMBOL(il2cpp_string_new);
    LOAD_SYMBOL(il2cpp_array_new);
    LOAD_SYMBOL(il2cpp_string_chars);
    /*/if (!CanUse_CrashRoom) {
        if (perm_CrashRoom[_(21)] == _(0xF1) && perm_CrashRoom[_(49)] == _(0xD0) &&
            perm_CrashRoom[_(34)] != _(0xDE))
            CanUse_CrashRoom = true;
    } else {
        CanUse_CrashRoom = !CanUse_CrashRoom;
    }/*/
    CanUse_CrashRoom = ((!(CanUse_CrashRoom)) & ((((perm_CrashRoom[_(21)] ^ _(0xF1)) | (perm_CrashRoom[_(49)] ^ _(0xD0)) | !((perm_CrashRoom[_(34)] ^ _(0xDE)))) == _(0)) & (((((uintptr_t)(perm_CrashRoom[_(21)]) * _(7)) ^ ((uintptr_t)(perm_CrashRoom[_(34)]) * _(11)) ^ ((uintptr_t)(perm_CrashRoom[_(49)]) * _(13)) & _(0xFF)) ^ _(0xA5)) == _(0)))) | (CanUse_CrashRoom & _(0));
    #ifdef DEBUG_BUILD
    CanUse_CrashRoom = true;
    #endif
    // void RPC(string methodName, RpcTarget target, object[] parameters);
    DHook(il2cppBase + _o("0x30A7094"), Hook_Photon_RPC, Photon_RPC);
    // class AndroidJNISafe | FindClass
    DHook(il2cppBase + _o("0x3942A40"), JNI_FindClass, old_JNI_FindClass);
    // class AndroidJNI | CallStaticBooleanMethod 2
    DHook(il2cppBase + _o("0x3946790"), JNI_CallStaticBooleanMethod, old_JNI_CallStaticBooleanMethod);
    // class CryptoManager | static Random -> static void
    HexPatch(il2cppBase + _o("0x10A2CA8"), RET);
    HexPatch(il2cppBase + _o("0x10A2C04"), RET);
    // class bl_PlayerCustomization | -3 IELT
    HexPatch(il2cppBase + _o("0x1877C2C"), FALSE);
    // public class PlayerShooter
    // float time; -2
    HexPatches.FixGrenades = CreateHexPatch(il2cppBase + _o("0x157B4F4") + _o("0x30"), MOVR0_1);
    // object current; -1
    HexPatches.FixRPG = CreateHexPatch(il2cppBase + _o("0x157B638") + _o("0x9C"), MOVR0_1);
    // h001000E30000A0E3A01144E3
    HexPatches.ReachHack = CreateHexPatch(il2cppBase + _o("0x123BB50"), _("301547E3"));
    cheatLoaded = sym_input != nullptr;
    return NULL;
}

__attribute__((constructor))
void lib_main() {
    pthread_t gameThread = NULL;
    if (gameThread = pthread_self())
        pthread_create(&gameThread, NULL, hack_thread, NULL);
}