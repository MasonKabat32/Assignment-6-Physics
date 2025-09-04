#include "NetStopPitch.h"
#ifdef AFTR_CONFIG_USE_BOOST 
#include "Vector.h"
#include "WO.h"
#include "GLView.h"
#include "WorldContainer.h"
#include "Spaceship.h"
namespace Aftr {
	NetMsgMacroDefinition(NetStopPitch);

	NetStopPitch::NetStopPitch() {
		//Not sure if I need to do anything here
	}

	NetStopPitch::~NetStopPitch() {
		//Not sure if I need to do anything here
	}

	bool NetStopPitch::toStream(NetMessengerStreamBuffer& os) {
		return true;
	}

	bool NetStopPitch::fromStream(NetMessengerStreamBuffer& is) {
		return true;
	}

	std::string NetStopPitch::toString() const {
		return "";
	}

	void NetStopPitch::onMessageArrived() {
		auto wrldList = ManagerGLView::getGLView()->getWorldContainer();

		for (size_t i = 0; i < wrldList->size(); i++) {
			if (wrldList->at(i)->getLabel() == "Spaceship1" || wrldList->at(i)->getLabel() == "Spaceship2") {
				Spaceship* ship = dynamic_cast<Spaceship*>(wrldList->at(i));
				if (ship) {
					ship->StopPitch();
				}
			}
		}
	}
}
#endif