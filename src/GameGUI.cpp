#include "GameGUI.h"
#include "AftrImGuiIncludes.h"
#include <fmt/core.h>
#include <chrono>

using namespace Aftr;
using namespace std;

void GameGUI::draw(float& passed_boost)
{
	//this->draw_orbit_controls();
	this->boost = passed_boost;
	constructMenu();
}

void GameGUI::constructMenu()
{
	static auto start_time = std::chrono::steady_clock::now();  // Start time of the race (stopwatch)
	static float elapsed_seconds = 0.0f;  // Store elapsed time

	// Calculate elapsed time every frame
	elapsed_seconds = std::chrono::duration<float>(std::chrono::steady_clock::now() - start_time).count();

	// Format elapsed time as MM:SS
	int minutes = static_cast<int>(elapsed_seconds) / 60;
	int seconds = static_cast<int>(elapsed_seconds) % 60;

	char time_str[16];
	snprintf(time_str, sizeof(time_str), "%02d:%02d", minutes, seconds);

	if (ImGui::Begin("Space Racer"))
	{
		ImGui::Text("Race Time: %s", time_str);
		ImGui::Text("Boost Meter");
		ImGui::ProgressBar(this->boost / this->master_boost, ImVec2(-1.0f, 0.0f));
		ImGui::End();
	}
}