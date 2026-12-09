#include <Geode/Geode.hpp>
#include <Geode/modify/CCDirector.hpp>
#include <cmath>

using namespace geode::prelude;

class $modify(MyBigDirector, CCDirector) {
    void willSwitchToScene(CCScene* scene) {
        CCDirector::willSwitchToScene(scene);

        if (scene != nullptr) {
            float tiLe = Mod::get()->getSettingValue<double>("scale-factor");
            for (auto* child : CCArrayExt<CCNode*>(scene->getChildren())) {
                child->setScale(child->getScale() * tiLe);
            }
        }
    }
};

$execute {
    listenForSettingChanges<double>("scale-factor", [](double value) {
        double roundedValue = std::round(value * 10.0) / 10.0;

        if (roundedValue <= 1.2) {
            Mod::get()->saveData();
            return;
        }

        if (roundedValue > 1.2) {
            geode::createQuickPopup(
                "Scale Warning",
                "Setting the scale too high (<cy>1.3x</c>) will cause some buttons to go off-screen and <cr>may block you from clicking the Back button to revert it</c>.",
                "Cancel",
                "Apply",
                [](auto, bool btn2) {
                    if (!btn2) {
                        Mod::get()->setSettingValue<double>("scale-factor", 1.2);
                        Mod::get()->saveData();
                    } else {
                        Mod::get()->setSettingValue<double>("scale-factor", 1.3);
                        Mod::get()->saveData();
                    }
                }
            );
        }
    });
}
