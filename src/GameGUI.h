#pragma once

#include "AftrConfig.h"
#ifdef  AFTR_CONFIG_USE_IMGUI

#include "Vector.h"
#include "Mat4.h"
#include <functional>
#include <chrono>

namespace Aftr
{
	class WO;

	class GameGUI
	{
	public:
		void draw(float &passed_boost);
		void decreaseBosst() { boost -= 5.f; }
		void increaseBoost() { boost += 0.25f; }
		void setMasterBoost(float m) { master_boost = m; }

	private:
		//I do not anticipate anthing will need to be private
		void constructMenu();
		float boost;
		float master_boost; //this one is to keep track of th current ships boost value
	};
}


#endif
