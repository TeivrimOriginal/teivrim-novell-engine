// Novell Engine regression tests
// 1) project.vne save/load round-trip (no field loss, escapes, missing/corrupt file safety)
// 2) GDI object leak check over many open/draw/save cycles (GetGuiResources)
// 3) ProjectManager persistence and rename with folder move
#include "EditorPanels.hpp"
#include "ProjectManager.hpp"
#include "WinAPIGraphics.hpp"
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <fstream>
#include <filesystem>
#ifdef _WIN32
#include <windows.h>
#endif

namespace fs = std::filesystem;

static int g_fail = 0;

static void Check(bool ok, const char* what) {
    if (!ok) { printf("FAIL: %s\n", what); g_fail++; }
    else printf("ok: %s\n", what);
}

static bool SameObj(const EditorObject& a, const EditorObject& b) {
    return a.name == b.name && a.type == b.type && a.spritePath == b.spritePath &&
           a.text == b.text && a.posX == b.posX && a.posY == b.posY &&
           a.sizeW == b.sizeW && a.sizeH == b.sizeH && a.visible == b.visible &&
           a.colorR == b.colorR && a.colorG == b.colorG && a.colorB == b.colorB &&
           a.startTick == b.startTick && a.endTick == b.endTick;
}

static bool SameLine(const ScriptLine& a, const ScriptLine& b) {
    return a.text == b.text && a.characterName == b.characterName &&
           a.spritePath == b.spritePath && a.backgroundPath == b.backgroundPath &&
           a.tick == b.tick;
}

int main() {
    const std::string work = "build/test_work";
    std::error_code ec;
    fs::remove_all(work, ec);
    fs::create_directories(work + "/projects/RoundTrip", ec);
    fs::create_directories(work + "/projects/Corrupt", ec);

    // ---------------- Test 1: round-trip ----------------
    printf("== project.vne round-trip ==\n");
    EditorWindow a;
    a.projectDir = work + "/projects/RoundTrip";

    EditorObject o1;
    o1.name = "Name|with\\pipes"; o1.type = "rectangle";
    o1.posX = -17; o1.posY = 42; o1.sizeW = 123; o1.sizeH = 45;
    o1.visible = false; o1.spritePath = "C:\\art\\img|1.png";
    o1.text = "line1\nline2|tail\\end";
    o1.colorR = 0; o1.colorG = 128; o1.colorB = 255;
    o1.startTick = 3; o1.endTick = 77;

    EditorObject o2;
    o2.name = "Hero"; o2.type = "sprite";
    o2.posX = 5; o2.posY = 6; o2.sizeW = 200; o2.sizeH = 300;
    o2.visible = true; o2.spritePath = "assets/Images/photo_2026-07-13_00-14-40.jpg";
    o2.text = ""; o2.colorR = 10; o2.colorG = 20; o2.colorB = 30;
    o2.startTick = 0; o2.endTick = 9999;

    EditorObject o3;
    o3.name = "Bg"; o3.type = "background";
    o3.posX = 0; o3.posY = 0; o3.sizeW = 800; o3.sizeH = 600;
    o3.visible = true; o3.spritePath = "";
    o3.text = "t"; o3.colorR = 255; o3.colorG = 255; o3.colorB = 255;
    o3.startTick = 1; o3.endTick = 2;

    a.hierarchy.objects.push_back(o1);
    a.hierarchy.objects.push_back(o2);
    a.hierarchy.objects.push_back(o3);

    ScriptLine l1; l1.text = "Say \"hi\"|pipe"; l1.characterName = "Alice";
    l1.spritePath = "s|1.png"; l1.backgroundPath = "bg\\1\\b.jpg"; l1.tick = 0;
    ScriptLine l2; l2.text = "second"; l2.characterName = ""; l2.tick = 1;
    ScriptLine l3; l3.text = "third\nline"; l3.characterName = "Bob";
    l3.spritePath = "s2.png"; l3.backgroundPath = "bg2.jpg"; l3.tick = 2;
    a.scriptPanel.lines.push_back(l1);
    a.scriptPanel.lines.push_back(l2);
    a.scriptPanel.lines.push_back(l3);

    a.SaveProject();
    Check(fs::exists(a.ProjectFilePath(), ec), "project.vne written to project folder");

    EditorWindow b;
    b.projectDir = a.projectDir;
    b.OpenProject();
    Check(b.hierarchy.objects.size() == a.hierarchy.objects.size(), "object count preserved");
    bool sameObj = (b.hierarchy.objects.size() == a.hierarchy.objects.size());
    if (sameObj) {
        for (size_t i = 0; i < b.hierarchy.objects.size(); i++) {
            if (!SameObj(a.hierarchy.objects[i], b.hierarchy.objects[i])) {
                printf("  object %zu differs\n", i);
                sameObj = false;
            }
        }
    }
    Check(sameObj, "all object fields preserved");

    bool sameLines = (b.scriptPanel.lines.size() == a.scriptPanel.lines.size());
    if (sameLines) {
        for (size_t i = 0; i < b.scriptPanel.lines.size(); i++) {
            if (!SameLine(a.scriptPanel.lines[i], b.scriptPanel.lines[i])) {
                printf("  line %zu differs\n", i);
                sameLines = false;
            }
        }
    }
    Check(sameLines, "all script line fields preserved");

    // Save of loaded project must be byte-identical
    std::string firstFile;
    { std::ifstream f(a.ProjectFilePath()); std::string line;
      while (std::getline(f, line)) firstFile += line + "\n"; }
    b.projectDir = work + "/projects/RoundTrip2";
    fs::create_directories(b.projectDir, ec);
    b.SaveProject();
    std::string secondFile;
    { std::ifstream f(b.ProjectFilePath()); std::string line;
      while (std::getline(f, line)) secondFile += line + "\n"; }
    Check(firstFile == secondFile, "re-save after load is identical");

    // ---------------- Test 1b: missing file ----------------
    printf("== missing project file ==\n");
    EditorWindow miss;
    miss.projectDir = work + "/projects/NoSuchProject";
    miss.OpenProject();
    Check(miss.hierarchy.objects.empty() && miss.scriptPanel.lines.empty(), "missing file opens as empty scene");

    // ---------------- Test 1c: corrupt / truncated file ----------------
    printf("== corrupt project file ==\n");
    {
        std::ofstream f(work + "/projects/Corrupt/project.vne");
        f << "5\n";
        f << "Name|rectangle\n";              // too few fields
        f << "A|B|1|2|3|4|1|s|t|1|2|3|4|5\n"; // valid
        f << "garbage line without pipes\n";
        f << "X|text|1|2|3|4|0|s|hello\n";    // too few
        f << "end|line|1|2|3|4|1|s|t|9|9|9|9|9\n";
        f << "2\n";
        f << "lt|Lc|ls|lb|0\n";
        f << "bad\n";
    }
    EditorWindow cor;
    cor.projectDir = work + "/projects/Corrupt";
    cor.OpenProject();
    Check(cor.hierarchy.objects.size() == 2, "corrupt file: only valid object lines loaded");
    Check(cor.scriptPanel.lines.size() == 1, "corrupt file: only valid script lines loaded");

    // ---------------- Test 2: GDI object leak check ----------------
    printf("== GDI leak check ==\n");
    WinAPIGraphics gfx;
    if (!gfx.Init("VNE Regression", 800, 600)) { printf("FAIL: gfx.Init\n"); return 1; }

    EditorWindow e;
    e.projectDir = work + "/projects/GdiLoop";
    fs::create_directories(e.projectDir, ec);
    e.hierarchy.objects.push_back(o2);
    e.hierarchy.objects.push_back(o3);
    e.scriptPanel.lines.push_back(l1);
    e.SaveProject();

    // warm-up: cache bitmap / font / panel state
    e.Layout(800, 600);
    gfx.BeginFrame();
    e.Draw(&gfx);
    gfx.EndFrame();

#ifdef _WIN32
    DWORD before = GetGuiResources(GetCurrentProcess(), GR_GDIOBJECTS);
    DWORD beforeUser = GetGuiResources(GetCurrentProcess(), GR_USEROBJECTS);
#endif
    const int N = 200;
    for (int i = 0; i < N; i++) {
        e.OpenProject();
        e.Layout(800, 600);
        e.assetBrowser.ScanDirectory();
        e.previewMode = (i % 3 == 0);
        gfx.BeginFrame();
        e.Draw(&gfx);
        gfx.DrawImage(0, 0, 16, 16, work + "/nonexistent_image.png");
        gfx.EndFrame();
        e.SaveProject();
    }
    e.previewMode = false;
#ifdef _WIN32
    DWORD after = GetGuiResources(GetCurrentProcess(), GR_GDIOBJECTS);
    DWORD afterUser = GetGuiResources(GetCurrentProcess(), GR_USEROBJECTS);
    long delta = (long)after - (long)before;
    long deltaUser = (long)afterUser - (long)beforeUser;
    printf("GDI objects: before=%lu after=%lu delta=%ld (iterations=%d)\n", before, after, delta, N);
    printf("USER objects: before=%lu after=%lu delta=%ld\n", beforeUser, afterUser, deltaUser);
    Check(delta <= 10, "GDI object count stable after loop");
    Check(deltaUser <= 10, "USER object count stable after loop");
#endif

    // after Shutdown, bitmap/font/DC must be released: no crash, window gone
    gfx.Shutdown();
    printf("gfx.Shutdown() ok\n");

    // ---------------- Test 3: ProjectManager ----------------
    printf("== ProjectManager ==\n");
    fs::create_directories(work + "/pm/projects/Old", ec);
    char oldCwd[260] = {};
#ifdef _WIN32
    GetCurrentDirectoryA(260, oldCwd);
    SetCurrentDirectoryA((work + "/pm").c_str());
#endif
    ProjectManager pm;
    pm.Load("projects.dat");
    Project p; p.name = "Old"; p.path = "projects/Old"; p.description = "d"; p.createdAt = "t";
    Check(pm.Add(p), "add project");
    Check(pm.GetCount() == 1, "project count 1");
    Check(pm.Rename("Old", "New"), "rename project");
    Check(pm.GetCount() == 1 && pm.List()[0].name == "New" && pm.List()[0].path == "projects/New",
          "rename updates name and path");
    Check(fs::exists("projects/New", ec) && !fs::exists("projects/Old", ec), "rename moves folder");

    ProjectManager pm2;
    pm2.Load("projects.dat");
    Check(pm2.GetCount() == 1 && pm2.List()[0].name == "New", "projects.dat persisted");
    Check(pm2.Delete("New"), "delete project");
    Check(pm2.GetCount() == 0, "project count 0 after delete");

#ifdef _WIN32
    SetCurrentDirectoryA(oldCwd);
#endif

    fs::remove_all(work, ec);

    if (g_fail == 0) { printf("REGRESSION OK\n"); return 0; }
    printf("REGRESSION FAILED: %d\n", g_fail);
    return 1;
}
