#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <string>
#include <vector>

using namespace geode::prelude;

// Solo visual: este mod NO cambia el polling rate real de ningun aparato.
static std::string textoAparatos() {
#ifdef GEODE_IS_WINDOWS
    bool mouse = false, teclado = false, control = false;
    UINT total = 0;

    if (GetRawInputDeviceList(nullptr, &total, sizeof(RAWINPUTDEVICELIST)) == 0 && total > 0) {
        std::vector<RAWINPUTDEVICELIST> lista(total);
        UINT leidos = GetRawInputDeviceList(lista.data(), &total, sizeof(RAWINPUTDEVICELIST));

        if (leidos != static_cast<UINT>(-1)) {
            for (UINT i = 0; i < leidos; i++) {
                if (lista[i].dwType == RIM_TYPEMOUSE) {
                    mouse = true;
                }
                else if (lista[i].dwType == RIM_TYPEKEYBOARD) {
                    teclado = true;
                }
                else {
                    RID_DEVICE_INFO info{};
                    info.cbSize = sizeof(info);
                    UINT size = sizeof(info);
                    UINT r = GetRawInputDeviceInfoW(lista[i].hDevice, RIDI_DEVICEINFO, &info, &size);

                    // usage page 1: 4 = joystick, 5 = gamepad
                    if (r != static_cast<UINT>(-1) && r > 0 && info.hid.usUsagePage == 1 &&
                        (info.hid.usUsage == 4 || info.hid.usUsage == 5)) {
                        control = true;
                    }
                }
            }
        }
    }

    std::string texto;
    if (mouse) texto += "Mouse: 8000 Hz\n";
    if (teclado) texto += "Teclado: 8000 Hz\n";
    if (control) texto += "Control: 8000 Hz\n";
    if (texto.empty()) texto = "Aparatos: 8000 Hz";
    return texto;
#else
    return "Pantalla tactil: 8000 Hz";
#endif
}

class $modify(HzMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto winSize = CCDirector::get()->getWinSize();
        auto label = CCLabelBMFont::create(textoAparatos().c_str(), "bigFont.fnt");
        label->setAnchorPoint({0.f, 1.f});
        label->setPosition({5.f, winSize.height * 0.78f});
        label->setScale(0.3f);
        label->setID("hz-menu-label"_spr);
        this->addChild(label, 100);

        return true;
    }
};

class $modify(HzPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        if (!PlayLayer::init(level, dontCreateObjects)) return false;

        if (Mod::get()->getSettingValue<bool>("mostrar-en-nivel")) {
            auto winSize = CCDirector::get()->getWinSize();
            auto label = CCLabelBMFont::create("8000 Hz", "bigFont.fnt");
            label->setAnchorPoint({0.f, 1.f});
            label->setPosition({4.f, winSize.height - 4.f});
            label->setScale(0.3f);
            label->setOpacity(120);
            label->setID("hz-level-label"_spr);
            m_uiLayer->addChild(label, 100);
        }

        return true;
    }
};
