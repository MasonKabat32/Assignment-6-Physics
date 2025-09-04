#include "NetYawRight.h"
#ifdef AFTR_CONFIG_USE_BOOST 
#include "Vector.h"
#include "WO.h"
#include "GLView.h"
#include "WorldContainer.h"
#include "Spaceship.h"
namespace Aftr {
	NetMsgMacroDefinition(NetYawRight);

	NetYawRight::NetYawRight() {
		//Not sure if I need to do anything here
	}

	NetYawRight::~NetYawRight() {
		//Not sure if I need to do anything here
	}

	bool NetYawRight::toStream(NetMessengerStreamBuffer& os) {
		return true;
	}

	bool NetYawRight::fromStream(NetMessengerStreamBuffer& is) {
		return true;
	}

	std::string NetYawRight::toString() const {
		return "";
	}

	void NetYawRight::onMessageArrived() {
		auto wrldList = ManagerGLView::getGLView()->getWorldContainer();

		for (size_t i = 0; i < wrldList->size(); i++) {
			if (wrldList->at(i)->getLabel() == "Spaceship1" || wrldList->at(i)->getLabel() == "Spaceship2") {
				Spaceship* ship = dynamic_cast<Spaceship*>(wrldList->at(i));
				if (ship) {
					ship->YawRight();
				}
			}
		}
	}
}
#endif