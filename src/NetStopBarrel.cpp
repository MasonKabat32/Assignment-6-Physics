#include "NetStopBarrel.h"
#ifdef AFTR_CONFIG_USE_BOOST 
#include "Vector.h"
#include "WO.h"
#include "GLView.h"
#include "WorldContainer.h"
#include "Spaceship.h"
namespace Aftr {
	NetMsgMacroDefinition(NetStopBarrel);

	NetStopBarrel::NetStopBarrel() {
		//Not sure if I need to do anything here
	}

	NetStopBarrel::~NetStopBarrel() {
		//Not sure if I need to do anything here
	}

	bool NetStopBarrel::toStream(NetMessengerStreamBuffer& os) {
		return true;
	}

	bool NetStopBarrel::fromStream(NetMessengerStreamBuffer& is) {
		return true;
	}

	std::string NetStopBarrel::toString() const {
		return "";
	}

	void NetStopBarrel::onMessageArrived() {
		auto wrldList = ManagerGLView::getGLView()->getWorldContainer();

		for (size_t i = 0; i < wrldList->size(); i++) {
			if (wrldList->at(i)->getLabel() == "Spaceship1" || wrldList->at(i)->getLabel() == "Spaceship2") {
				Spaceship* ship = dynamic_cast<Spaceship*>(wrldList->at(i));
				if (ship) {
					ship->StopBarrelRoll();
				}
			}
		}
	}
}
#endif