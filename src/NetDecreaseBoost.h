#pragma once
#include "NetMsg.h"
#ifdef AFTR_CONFIG_USE_BOOST
namespace Aftr
{
	class NetDecreaseBoost : public NetMsg {


	public:
		NetMsgMacroDeclaration(NetDecreaseBoost);

		NetDecreaseBoost();
		virtual ~NetDecreaseBoost();
		virtual bool toStream(NetMessengerStreamBuffer& os); //This used to be const but we want to continuously update the x position
		virtual bool fromStream(NetMessengerStreamBuffer& is); //not sure what to do with this yet
		virtual void onMessageArrived(); //handles whatever we need to when a message is received
		virtual std::string toString() const; //Meant for debugging


	protected:

	};
}

#endif
