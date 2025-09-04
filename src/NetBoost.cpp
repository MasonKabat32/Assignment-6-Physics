#include "NetBoost.h"
#ifdef AFTR_CONFIG_USE_BOOST 
#include "Vector.h"
#include "WO.h"
#include "GLView.h"
#include "WorldContainer.h"
#include "Spaceship.h"
#include "GLViewNewModule.h"
namespace Aftr {
	NetMsgMacroDefinition(NetBoost);

	NetBoost::NetBoost() {
		//Not sure if I need to do anything here
	}

	NetBoost::~NetBoost() {
		//Not sure if I need to do anything here
	}

	bool NetBoost::toStream(NetMessengerStreamBuffer& os) {
		return true;
	}

	bool NetBoost::fromStream(NetMessengerStreamBuffer& is) {
		return true;
	}

	std::string NetBoost::toString() const {
		return "";
	}

	void NetBoost::onMessageArrived() {
		auto wrldList = ManagerGLView::getGLView()->getWorldContainer();
		GLViewNewModule* glv = dynamic_cast<GLViewNewModule*>(ManagerGLView::getGLView());
		if (!glv) {
			std::cout << "GLView is not of type GLViewNewModule" << std::endl;
			return;
		}
		for (size_t i = 0; i < wrldList->size(); i++) {
			if (wrldList->at(i)->getLabel() == "Spaceship1" || wrldList->at(i)->getLabel() == "Spaceship2") {
				Spaceship* ship = dynamic_cast<Spaceship*>(wrldList->at(i));
				if (ship) {
					ship->Boost();
					glv->boost -= 5.0f;
					glv->race_gui.decreaseBosst();
				}
			}
		}
	}
}
#endif