#include "NetMoveForward.h"
#ifdef AFTR_CONFIG_USE_BOOST 
#include "Vector.h"
#include "WO.h"
#include "GLView.h"
#include "WorldContainer.h"
#include "Spaceship.h"
#include "NetBarrelLeft.h"
namespace Aftr {
	NetMsgMacroDefinition(NetBarrelLeft);

	NetBarrelLeft::NetBarrelLeft() {
		//Not sure if I need to do anything here
	}

	NetBarrelLeft::~NetBarrelLeft() {
		//Not sure if I need to do anything here
	}

	bool NetBarrelLeft::toStream(NetMessengerStreamBuffer& os) {
		return true;
	}

	bool NetBarrelLeft::fromStream(NetMessengerStreamBuffer& is) {
		return true;
	}

	std::string NetBarrelLeft::toString() const {
		return "";
	}

	void NetBarrelLeft::onMessageArrived() {
		auto wrldList = ManagerGLView::getGLView()->getWorldContainer();

		for (size_t i = 0; i < wrldList->size(); i++) {
			if (wrldList->at(i)->getLabel() == "Spaceship1" || wrldList->at(i)->getLabel() == "Spaceship2") {
				Spaceship* ship = dynamic_cast<Spaceship*>(wrldList->at(i));
				if (ship) {
					ship->BarrelLeft();
				}
			}
		}
	}
}
#endif