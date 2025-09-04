#pragma once

#include "GLView.h"
#include "PxPhysicsAPI.h"
#include "AftrImGui_MenuBar.h"
#include "AftrImGui_WO_Editor.h"
#include "AftrImGui_NewModule.h"
#include "Spaceship.h"
#include "laser.h"
#include "irrKlang.h"
#include "GameGUI.h"
#include "laser.h"
#include "NetMessengerClient.h"
#include "Messenger.h"
#include "NetMoveForward.h"
#include "NetBarrelRight.h"
#include "NetBarrelLeft.h"
#include "NetPitchUp.h"
#include "NetPitchDown.h"
#include "NetYawLeft.h"
#include "NetYawRight.h"
#include "NetBoost.h"
#include "NetShootLaser.h"
#include "NetStop.h"
#include "NetStopPitch.h"
#include "NetStopYaw.h"
#include "NetStopBarrel.h"
using namespace physx;
using namespace irrklang;
using namespace std;

namespace Aftr
{
   class Camera;
   class WOImGui;

/**
   \class GLViewNewModule
   \author Scott Nykl 
   \brief A child of an abstract GLView. This class is the top-most manager of the module.

   Read \see GLView for important constructor and init information.

   \see GLView

    \{
*/

   class CollisionCallback : public physx::PxSimulationEventCallback { //callback used to detect collisions in the physx scene
   public:
	   void onContact(const physx::PxContactPairHeader& pairHeader, const physx::PxContactPair* pairs, const physx::PxU32 nbPairs) override {
		   cout << "collision detected" << endl;
		   collision = true;
	   }

	   void onTrigger(physx::PxTriggerPair* pairs, physx::PxU32 count) override {} //unused functions but they need to be implemented
	   void onConstraintBreak(physx::PxConstraintInfo* constraints, physx::PxU32 count) override {}
	   void onWake(physx::PxActor** actors, physx::PxU32 count) override {}
	   void onSleep(physx::PxActor** actors, physx::PxU32 count) override {}
	   void onAdvance(const physx::PxRigidBody* const*, const physx::PxTransform*, const physx::PxU32) override {}

	   bool collision = false;
   };

class GLViewNewModule : public GLView
{
public:
   static GLViewNewModule* New( const std::vector< std::string >& outArgs );
   virtual ~GLViewNewModule();
   virtual void updateWorld() override; ///< Called once per frame
   virtual void loadMap() override; ///< Called once at startup to build this module's scene
   virtual void createNewModuleWayPoints();
   virtual void onResizeWindow( GLsizei width, GLsizei height ) override;
   virtual void onMouseDown( const SDL_MouseButtonEvent& e ) override;
   virtual void onMouseUp( const SDL_MouseButtonEvent& e ) override;
   virtual void onMouseMove( const SDL_MouseMotionEvent& e ) override;
   virtual void onKeyDown( const SDL_KeyboardEvent& key ) override;
   virtual void onKeyUp( const SDL_KeyboardEvent& key ) override;
   physx::PxFilterFlags customFilterShader(
	   physx::PxFilterObjectAttributes attributes0, physx::PxFilterData filterData0,
	   physx::PxFilterObjectAttributes attributes1, physx::PxFilterData filterData1,
	   physx::PxPairFlags& pairFlags, const void* /*constantBlock*/, physx::PxU32 /*constantBlockSize*/);
   float boost = 300.0f; //boost meter 
   GameGUI race_gui;
   bool PhysXRunning = false;
   Spaceship* ship1 = nullptr;
   laser* ship1laser = nullptr;
   float shotcount = 0.0f; //just a precaution to make sure we only shoot one at a time for now
   physx::PxPhysics* p;
   physx::PxScene* scene;
   ISound* LaserFire = nullptr;
   ISoundEngine* engine = nullptr; //irrklang stuff


protected:
   GLViewNewModule( const std::vector< std::string >& args );
   virtual void onCreate();
   WOImGui* gui = nullptr; //The GUI which contains all ImGui widgets
   WOImGui* gameGui = nullptr; //This 
   AftrImGui_MenuBar menu;      //The Menu bar at the top of the GUI window
   AftrImGui_WO_Editor wo_editor;//The WO Editor to mutate a selected WO
   AftrImGui_NewModule orbit_gui;
   WO* moon = nullptr;
   WO* gulfstream = nullptr;
   //WO* laser = nullptr;
   physx::PxDefaultAllocator a;
   physx::PxDefaultErrorCallback e;
   physx::PxFoundation* f; //= PxCreateFoundation(PX_PHYSICS_VERSION, this->a, this->e);;
   physx::PxU32 numActors = 1; //the number of physics actors that will be in the simulation
   bool collision = false; //used to check if a collision has occurred
   PxBoxGeometry ship1Box = PxBoxGeometry(3, 2.5, 1.65); //ship 1's box geometry
   CollisionCallback crashDetector; //callback used to detect collisions in the physx scene
   ISound* crash = nullptr;
   ISound* theme = nullptr;
   shared_ptr<NetMessengerClient> client = nullptr;
   Messenger* msg = nullptr;
   NetMessengerStreamBuffer* ForwardOs = nullptr; //in and out streams for network messages
   NetMessengerStreamBuffer* ForwardIs = nullptr;
   NetMessengerStreamBuffer* PitchUpOs = nullptr;
   NetMessengerStreamBuffer* PitchUpIs = nullptr;
   NetMessengerStreamBuffer* PitchDownOs = nullptr;
   NetMessengerStreamBuffer* PitchDownIs = nullptr;
   NetMessengerStreamBuffer* YawLeftOs = nullptr;
   NetMessengerStreamBuffer* YawLeftIs = nullptr;
   NetMessengerStreamBuffer* YawRightOs = nullptr;
   NetMessengerStreamBuffer* YawRightIs = nullptr;
   NetMessengerStreamBuffer* BarrelLeftOs = nullptr;
   NetMessengerStreamBuffer* BarrelLeftIs = nullptr;
   NetMessengerStreamBuffer* BarrelRightOs = nullptr;
   NetMessengerStreamBuffer* BarrelRightIs = nullptr;
   NetMessengerStreamBuffer* BoostOs = nullptr;
   NetMessengerStreamBuffer* BoostIs = nullptr;
   NetMessengerStreamBuffer* StopOs = nullptr;
   NetMessengerStreamBuffer* StopIs = nullptr;
   NetMessengerStreamBuffer* StopBarrelIs = nullptr;
   NetMessengerStreamBuffer* StopBarrelOs = nullptr;
   NetMessengerStreamBuffer* StopPitchIs = nullptr;
   NetMessengerStreamBuffer* StopPitchOs = nullptr;
   NetMessengerStreamBuffer* StopYawIs = nullptr;
   NetMessengerStreamBuffer* StopYawOs = nullptr;
   NetMessengerStreamBuffer* DecreaseBoostOs = nullptr;
   NetMessengerStreamBuffer* DecreaseBoostIs = nullptr;
   NetMessengerStreamBuffer* NetLaserShot = nullptr;
   NetMoveForward* ForwardMsg = nullptr; //net messages for ship movement
   NetBarrelRight* BarrelRightMsg = nullptr;
   NetBarrelLeft* BarrelLeftMsg = nullptr;
   NetPitchUp* PitchUpMsg = nullptr;
   NetPitchDown* PitchDownMsg = nullptr;
   NetYawLeft* YawLeftMsg = nullptr;
   NetYawRight* YawRightMsg = nullptr;
   NetBoost* BoostMsg = nullptr;
   NetShootLaser* ShootLaserMsg = nullptr;
   NetStop* StopMsg = nullptr;
   NetStopPitch* StopPitchMsg = nullptr;
   NetStopYaw* StopYawMsg = nullptr;
   NetStopBarrel* StopBarrelMsg = nullptr;
   //will need to figure out something for the laser shots
   
};

/** \} */

} //namespace Aftr
