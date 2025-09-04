#include "NetDecreaseBoost.h"
#ifdef AFTR_CONFIG_USE_BOOST 
#include "Vector.h"
#include "WO.h"
#include "GLView.h"
#include "GLViewNewModule.h"
#include "WorldContainer.h"
#include "Spaceship.h"
namespace Aftr {
	NetMsgMacroDefinition(NetDecreaseBoost);

	NetDecreaseBoost::NetDecreaseBoost() {
		//Not sure if I need to do anything here
	}

	NetDecreaseBoost::~NetDecreaseBoost() {
		//Not sure if I need to do anything here
	}

	bool NetDecreaseBoost::toStream(NetMessengerStreamBuffer& os) {
		return true;
	}

	bool NetDecreaseBoost::fromStream(NetMessengerStreamBuffer& is) {
		return true;
	}

	std::string NetDecreaseBoost::toString() const {
		return "";
	}

	void NetDecreaseBoost::onMessageArrived() {
		auto wrldList = ManagerGLView::getGLView()->getWorldContainer();

		for (size_t i = 0; i < wrldList->size(); i++) {
			if (wrldList->at(i)->getLabel() == "Spaceship1" || wrldList->at(i)->getLabel() == "Spaceship2") {
				Spaceship* ship = dynamic_cast<Spaceship*>(wrldList->at(i));
				if (ship) {
					ship->StopYaw();
				}
			}
		}

		auto manager = ManagerGLView::getGLView();

		GLViewNewModule* glv = dynamic_cast<GLViewNewModule*>(manager);

		if (glv) {
			glv->boost -= 5.0f;
			glv->race_gui.decreaseBosst();
		}
	}
}
#endif