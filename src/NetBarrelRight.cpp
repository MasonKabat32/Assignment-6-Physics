#include "NetMoveForward.h"
#ifdef AFTR_CONFIG_USE_BOOST 
#include "Vector.h"
#include "WO.h"
#include "GLView.h"
#include "WorldContainer.h"
#include "Spaceship.h"
#include "NetBarrelRight.h"
namespace Aftr {
	NetMsgMacroDefinition(NetBarrelRight);

	NetBarrelRight::NetBarrelRight() {
		//Not sure if I need to do anything here
	}

	NetBarrelRight::~NetBarrelRight() {
		//Not sure if I need to do anything here
	}

	bool NetBarrelRight::toStream(NetMessengerStreamBuffer& os) {
		return true;
	}

	bool NetBarrelRight::fromStream(NetMessengerStreamBuffer& is) {
		return true;
	}

	std::string NetBarrelRight::toString() const {
		return "";
	}

	void NetBarrelRight::onMessageArrived() {
		auto wrldList = ManagerGLView::getGLView()->getWorldContainer();

		for (size_t i = 0; i < wrldList->size(); i++) {
			if (wrldList->at(i)->getLabel() == "Spaceship1" || wrldList->at(i)->getLabel() == "Spaceship2") {
				Spaceship* ship = dynamic_cast<Spaceship*>(wrldList->at(i));
				if (ship) {
					ship->BarrelRight();
				}
			}
		}
	}
}
#endif