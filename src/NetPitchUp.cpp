#include "NetPitchUp.h"
#ifdef AFTR_CONFIG_USE_BOOST 
#include "Vector.h"
#include "WO.h"
#include "GLView.h"
#include "WorldContainer.h"
#include "Spaceship.h"
namespace Aftr {
	NetMsgMacroDefinition(NetPitchUp);

	NetPitchUp::NetPitchUp() {
		//Not sure if I need to do anything here
	}

	NetPitchUp::~NetPitchUp() {
		//Not sure if I need to do anything here
	}

	bool NetPitchUp::toStream(NetMessengerStreamBuffer& os) {
		return true;
	}

	bool NetPitchUp::fromStream(NetMessengerStreamBuffer& is) {
		return true;
	}

	std::string NetPitchUp::toString() const {
		return "";
	}

	void NetPitchUp::onMessageArrived() {
		auto wrldList = ManagerGLView::getGLView()->getWorldContainer();

		for (size_t i = 0; i < wrldList->size(); i++) {
			if (wrldList->at(i)->getLabel() == "Spaceship1" || wrldList->at(i)->getLabel() == "Spaceship2") {
				Spaceship* ship = dynamic_cast<Spaceship*>(wrldList->at(i));
				if (ship) {
					ship->PitchUp();
				}
			}
		}
	}
}
#endif