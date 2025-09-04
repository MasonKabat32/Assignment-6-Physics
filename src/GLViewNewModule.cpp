#include "GLViewNewModule.h"

#include "WorldList.h" //This is where we place all of our WOs
#include "ManagerOpenGLState.h" //We can change OpenGL State attributes with this
#include "Axes.h" //We can set Axes to on/off with this
#include "PhysicsEngineODE.h"

#include "extensions/PxDefaultErrorCallback.h"
#include "extensions/PxDefaultAllocator.h"
#include "PxPhysicsAPI.h"

//Different WO used by this module
#include "WO.h"
#include "WOStatic.h"
#include "WOStaticPlane.h"
#include "WOStaticTrimesh.h"
#include "WOTrimesh.h"
#include "WOHumanCyborg.h"
#include "WOHumanCal3DPaladin.h"
#include "WOWayPointSpherical.h"
#include "WOLight.h"
#include "WOSkyBox.h"
#include "WOCar1970sBeater.h"
#include "Camera.h"
#include "CameraStandard.h"
#include "CameraChaseActorSmooth.h"
#include "CameraChaseActorAbsNormal.h"
#include "CameraChaseActorRelNormal.h"
#include "Model.h"
#include "ModelDataShared.h"
#include "ModelMesh.h"
#include "ModelMeshDataShared.h"
#include "ModelMeshSkin.h"
#include "WONVStaticPlane.h"
#include "WONVPhysX.h"
#include "WONVDynSphere.h"
#include "WOImGui.h" //GUI Demos also need to #include "AftrImGuiIncludes.h"
#include "AftrImGuiIncludes.h"
#include "AftrGLRendererBase.h"
#include "MGLIndexedGeometry.h"
#include "IndexedGeometrySphereTriStrip.h"
#include "WOAxesTubes.h"
#include "AftrTimer.h"
#include <chrono>
#include <vector>
#include "irrKlang.h"
#include "GameGUI.h"
#include "laser.h"

physx::PxFilterFlags customFilterShader(
    physx::PxFilterObjectAttributes attributes0, physx::PxFilterData filterData0,
    physx::PxFilterObjectAttributes attributes1, physx::PxFilterData filterData1,
    physx::PxPairFlags& pairFlags, const void* /*constantBlock*/, physx::PxU32 /*constantBlockSize*/)
{
    // Always allow collision
    pairFlags = physx::PxPairFlag::eCONTACT_DEFAULT;

    // Enable contact reporting if requested
    if (filterData0.word2 & PxPairFlag::eNOTIFY_TOUCH_FOUND || filterData1.word2 & PxPairFlag::eNOTIFY_TOUCH_FOUND)
    {
        pairFlags |= PxPairFlag::eNOTIFY_TOUCH_FOUND;
    }

    return physx::PxFilterFlag::eDEFAULT;
}


using namespace Aftr;
using namespace std;
using namespace physx;
using namespace irrklang;

GLViewNewModule* GLViewNewModule::New( const std::vector< std::string >& args )
{
   GLViewNewModule* glv = new GLViewNewModule( args );
   glv->init( Aftr::GRAVITY, Vector( 0, 0, -1.0f ), "aftr.conf", PHYSICS_ENGINE_TYPE::petODE );
   glv->onCreate();
   return glv;
}


GLViewNewModule::GLViewNewModule( const std::vector< std::string >& args ) : GLView( args )
{
   //Initialize any member variables that need to be used inside of LoadMap() here.
   //Note: At this point, the Managers are not yet initialized. The Engine initialization
   //occurs immediately after this method returns (see GLViewNewModule::New() for
   //reference). Then the engine invoke's GLView::loadMap() for this module.
   //After loadMap() returns, GLView::onCreate is finally invoked.

   //The order of execution of a module startup:
   //GLView::New() is invoked:
   //    calls GLView::init()
   //       calls GLView::loadMap() (as well as initializing the engine's Managers)
   //    calls GLView::onCreate()

   //GLViewNewModule::onCreate() is invoked after this module's LoadMap() is completed.
}


void GLViewNewModule::onCreate()
{
   //GLViewNewModule::onCreate() is invoked after this module's LoadMap() is completed.
   //At this point, all the managers are initialized. That is, the engine is fully initialized.

   if( this->pe != NULL )
   {
      //optionally, change gravity direction and magnitude here
      //The user could load these values from the module's aftr.conf
      this->pe->setGravityNormalizedVector( Vector( 0,0,-1.0f ) );
      this->pe->setGravityScalar( Aftr::GRAVITY );
   }
   this->setActorChaseType( STANDARDEZNAV ); //Default is STANDARDEZNAV mode
   //this->setNumPhysicsStepsPerRender( 0 ); //pause physics engine on start up; will remain paused till set to 1
}


GLViewNewModule::~GLViewNewModule()
{
   //Implicitly calls GLView::~GLView()
    PX_RELEASE(this->scene);
    //PX_RELEASE(this->d)
    PX_RELEASE(this->p);
    PX_RELEASE(this->f);
	delete this->engine;
    delete this->msg;
	delete this->ForwardIs;
	delete this->ForwardOs;
	delete this->PitchUpIs;
	delete this->PitchUpOs;
	delete this->PitchDownIs;
	delete this->PitchDownOs;
	delete this->YawLeftIs;
	delete this->YawLeftOs;
	delete this->YawRightIs;
	delete this->YawRightOs;
	delete this->BarrelLeftIs;
	delete this->BarrelLeftOs;
	delete this->BarrelRightIs;
	delete this->BarrelRightOs;
	delete this->BoostIs;
	delete this->BoostOs;
	delete this->StopIs;
	delete this->StopOs;
	delete this->StopBarrelIs;
	delete this->StopBarrelOs;
	delete this->StopPitchIs;
	delete this->StopPitchOs;
	delete this->StopYawIs;
	delete this->StopYawOs;
	delete this->DecreaseBoostIs;
	delete this->DecreaseBoostOs;
    delete this->NetLaserShot;
	delete this->ForwardMsg;
    delete this->BarrelRightMsg;
    delete this->BarrelLeftMsg;
    delete this->PitchUpMsg;
	delete this->PitchDownMsg;
	delete this->YawLeftMsg;
	delete this->YawRightMsg;
	delete this->BoostMsg;
	delete this->ShootLaserMsg;
	delete this->StopMsg;
    delete this->StopPitchMsg;
	delete this->StopYawMsg;
	delete this->StopBarrelMsg;
    //getting rid of the sound engine
	//this->engine->drop(); //delete the irrKlang sound engine
}


void GLViewNewModule::updateWorld()
{
   GLView::updateWorld(); //Just call the parent's update world first.
                          //If you want to add additional functionality, do it after
                          //this call.

   //Customize the world's behavior. Typically one would call a function to keep this short
   //but for the sake of a minimial example, we'll do something mildly interesting here

   if( this->gulfstream != nullptr && this->moon != nullptr )
      this->moon->setPose( 
         this->orbit_gui.compute_pose( this->gulfstream->getModel()->getPose() ) );


   //physx stuff
   //update positions of physics actors
   if (this->PhysXRunning)
   {

       unsigned int dt = ManagerSDLTime::getTimeSinceLastMainLoopIteration();
       if (dt == 0)
       {
           dt = 16;
       }
       physx::PxU32 errorState = 0;
       this->scene->simulate(1.0f / 60.0f); //this is succeeding
       this->scene->fetchResults(true);
       {
           physx::PxU32 numActors = 0;
           //update each actors positions
           physx::PxActor** actors = this->scene->getActiveActors(numActors);
           for (physx::PxU32 i = 0; i < numActors; i++) //we are at least coming into this loop
           {
               physx::PxActor* actor = actors[i];
               //get the pose from the actor
               if (actor->is<physx::PxRigidDynamic>())
               {
                   /* physx::PxRigidDynamic* body = actor->is<physx::PxRigidDynamic>();
                    physx::PxTransform pose = body->getGlobalPose();*/
                   /*Spaceship* wo = static_cast<Spaceship*>(actor->userData); //og updating the physics bodies
                   wo->updatePoseFromPhysicsEngine(actor);*/

                   void* userPtr = actor->userData; //how to identify if the object is a ship or a laser shot

                   if (Spaceship* ship = static_cast<Spaceship*>(userPtr))
                   {
                       ship->updatePoseFromPhysicsEngine(actor);
                   }
                   else if (laser* shot = static_cast<laser*>(userPtr))
                   {
                       shot->updatePoseFromPhysicsEngine(actor);
                   }
               }
           }

       }

       //check if there was a collision here
	   if (this->crashDetector.collision)
	   {
		   this->crashDetector.collision = false;
           if (!this->crash || this->crash->isFinished())
           {
               this->crash = this->engine->play2D("../mm/sounds/spaceshipCrash.wav", false, false, true);
               if (this->crash) {
                   this->crash->setVolume(0.2f);
               }
           }
	   }

       //check if the ships laser needs to be despawned
       if (this->shotcount == 1.0f) {
           if (this->ship1laser->done) {
			   delete this->ship1laser; //delete the laser shot
			   this->ship1laser = nullptr; //set the laser shot to nullptr
			   this->shotcount = 0.0f; //reset the shot count
           }
       }
   }

   if (this->boost < 300) {
	   this->boost += 0.25f;
	   this->race_gui.increaseBoost();
   }
}


void GLViewNewModule::onResizeWindow( GLsizei width, GLsizei height )
{
   GLView::onResizeWindow( width, height ); //call parent's resize method.
}


void GLViewNewModule::onMouseDown( const SDL_MouseButtonEvent& e )
{
   GLView::onMouseDown( e );
}


void GLViewNewModule::onMouseUp( const SDL_MouseButtonEvent& e )
{
   GLView::onMouseUp( e );
}


void GLViewNewModule::onMouseMove( const SDL_MouseMotionEvent& e )
{
   GLView::onMouseMove( e );
}


void GLViewNewModule::onKeyDown( const SDL_KeyboardEvent& key )
{
   GLView::onKeyDown( key );
   if( key.keysym.sym == SDLK_0 )
      this->setNumPhysicsStepsPerRender( 1 );

   if( key.keysym.sym == SDLK_w )
   {
       //this->cam->moveInLookDirection(); //this should also call move forward locally as well
       if (this->ship1 != nullptr && this->PhysXRunning) {
		   //this->ship1->MoveForward();
           this->msg->size = 50;
           this->client->sendNetMsgSynchronousTCP(*this->ForwardMsg);
		   this->ForwardMsg->onMessageArrived();
       }
   }
   else if (key.keysym.sym == SDLK_UP) {
	   if (this->ship1 != nullptr && this->PhysXRunning) {
		   //this->ship1->PitchUp();
		   this->client->sendNetMsgSynchronousTCP(*this->PitchUpMsg);
		   this->PitchUpMsg->onMessageArrived();
	   }
   }
   else if (key.keysym.sym == SDLK_DOWN) {
       if (this->ship1 != nullptr && this->PhysXRunning) {
		   //this->ship1->PitchDown();
		   this->client->sendNetMsgSynchronousTCP(*this->PitchDownMsg);
		   this->PitchDownMsg->onMessageArrived();
       }
   }
   else if (key.keysym.sym == SDLK_LEFT) {
       if (this->ship1 != nullptr && this->PhysXRunning) {
           //this->ship1->YawLeft();
		   this->client->sendNetMsgSynchronousTCP(*this->YawLeftMsg);
		   this->YawLeftMsg->onMessageArrived();
       }
   }
   else if (key.keysym.sym == SDLK_RIGHT) {
       if (this->ship1 != nullptr && this->PhysXRunning) {
           //this->ship1->YawRight();
		   this->client->sendNetMsgSynchronousTCP(*this->YawRightMsg);
		   this->YawRightMsg->onMessageArrived();
       }
   }
   else if (key.keysym.sym == SDLK_2)
   {
       if (this->PhysXRunning)
       {
		   this->PhysXRunning = false;
       }
       else //could potentially mess up the simulation but for testing this is ok for now
       {
		   this->PhysXRunning = true;
       }
   }
   else if (key.keysym.sym == SDLK_a) {
	   if (this->ship1 != nullptr && this->PhysXRunning) {
		   //this->ship1->BarrelLeft();
		   this->client->sendNetMsgSynchronousTCP(*this->BarrelLeftMsg);
		   this->BarrelLeftMsg->onMessageArrived();
	   }
   }
   else if (key.keysym.sym == SDLK_d) {
       if (this->ship1 != nullptr && this->PhysXRunning) {
		   //this->ship1->BarrelRight();
		   this->client->sendNetMsgSynchronousTCP(*this->BarrelRightMsg);
		   this->BarrelRightMsg->onMessageArrived();
	   }
   }
   else if (key.keysym.sym == SDLK_SPACE) {
	   if (this->ship1 != nullptr && this->PhysXRunning) {
           if(this->boost >= 0){
               //call the ships boost function here
               /*cout << "boosting" << endl;
               this->ship1->Boost();
			   this->boost -= 5.0f;
			   this->race_gui.decreaseBosst();*/
			   this->client->sendNetMsgSynchronousTCP(*this->BoostMsg);
			   this->BoostMsg->onMessageArrived();
           }
	   }
   }
   else if (key.keysym.sym == SDLK_c) { //to shoot a laser may want to change the key binding later
     //  cout << "C KEY PRESSED" << endl;
     //  if (this->ship1laser != nullptr) {
     //      cout << "Laser not deleted right" << endl;
     //  }

     //  if (this->ship1 != nullptr && this->PhysXRunning && this->shotcount == 0 && this->ship1laser == nullptr) { //remove the shoutcount check later
		   //this->shotcount += 1.0f; //again do not forget to remove this later
     //      Mat4 ship1matrix = this->ship1->getDisplayMatrix();
		   //cout << "SHIP1 MATRIX IS: " << ship1matrix << endl;
     //      physx::PxTransform physTransform = this->ship1->getActor()->getGlobalPose(); //get the global transform of the actual physics actor
     //      Vector laserPos = this->cam->getPosition() + (this->cam->getLookDirection() * 25.0f); //camera look direction translated 20 units forward for laser
     //      this->ship1laser = laser::New("../mm/models/lasershot/blaster_shot_thin.obj", Vector(1.0f, 1.0f, 1.0f), MESH_SHADING_TYPE::mstAUTO, this->p, this->scene, nullptr, ship1matrix, laserPos, physTransform);
     //      this->ship1laser->setDisplayMatrix(ship1matrix); //Uncomment if this plan does not work
     //      this->ship1laser->setPosition(laserPos);
     //      this->ship1laser->renderOrderType = RENDER_ORDER_TYPE::roOPAQUE;
     //      this->ship1laser->upon_async_model_loaded([this]()
     //          {
     //              vector<ModelMesh*> meshes = this->ship1laser->getModel()->getModelDataShared()->getModelMeshes();
     //              for (ModelMesh* mesh : meshes) {
     //                  vector<ModelMeshSkin>& skins = mesh->getSkins();
     //                  for (ModelMeshSkin& skin : skins) {
     //                      skin.setAmbient(aftrColor4f(0.2f, 0.0f, 0.0f, 1.0f)); //Color of object when it is not in any light
     //                      skin.setDiffuse(aftrColor4f(1.0f, 0.0f, 0.0f, 1.0f)); //Diffuse color components (ie, matte shading color of this object) // Make it blue? Why not?
     //                      skin.setSpecular(aftrColor4f(0.5f, 0.5f, 0.5f, 1.0f)); //Specular color component (ie, how "shiney" it is)
     //                      skin.setSpecularCoefficient(20); // How "sharp" are the specular highlights (bigger is sharper, 1000 is very sharp, 10 is very dull)
     //                  }
     //              }
     //          });
     //      this->ship1laser->setLabel("ship1lasershot");
     //      this->worldLst->push_back(this->ship1laser);
     //      cout << "LASER SHOULD HAVE SHOT" << endl;

     //      if (this->engine != nullptr) {
     //          this->LaserFire = this->engine->play2D("../mm/sounds/laser_cannon.wav", false, false, true);
     //          this->LaserFire->setVolume(0.15);
     //      }
     //  }

	 this->client->sendNetMsgSynchronousTCP(*this->ShootLaserMsg);
	 this->ShootLaserMsg->onMessageArrived();
   }
   else if (key.keysym.sym == SDLK_f) {
       //this->ship1->Stop();
	   this->client->sendNetMsgSynchronousTCP(*this->StopMsg);
	   this->StopMsg->onMessageArrived();
   }
   else if (key.keysym.sym == SDLK_5) { //5 key to connect the clients which eventually you will need a button for
       client = NetMessengerClient::New("192.168.1.193", "12683"); //will need to put the updated IP of PC here when ready to connect
       std::cout << "Client Created..." << std::endl;
   }
}


void GLViewNewModule::onKeyUp( const SDL_KeyboardEvent& key )
{
   GLView::onKeyUp( key );
   if (key.keysym.sym == SDLK_UP || key.keysym.sym == SDLK_DOWN)
   {
	   if (this->ship1 != nullptr && this->PhysXRunning) {
		   //this->ship1->StopPitch();
		   this->client->sendNetMsgSynchronousTCP(*this->StopPitchMsg);
		   this->StopPitchMsg->onMessageArrived();
	   }
   }
   else if (key.keysym.sym == SDLK_LEFT || key.keysym.sym == SDLK_RIGHT)
   {
	   if (this->ship1 != nullptr && this->PhysXRunning) {
		   //this->ship1->StopYaw();
		   this->client->sendNetMsgSynchronousTCP(*this->StopYawMsg);
		   this->StopYawMsg->onMessageArrived();
	   }
   }
   else if (key.keysym.sym == SDLK_a || key.keysym.sym == SDLK_d)
   {
       if (this->ship1 != nullptr && this->PhysXRunning) {
           //this->ship1->StopBarrelRoll();
		   this->client->sendNetMsgSynchronousTCP(*this->StopBarrelMsg);
		   this->StopBarrelMsg->onMessageArrived();
       }
   }
}

//physx::PxFilterFlags customFilterShader(
//    physx::PxFilterObjectAttributes attributes0, physx::PxFilterData filterData0,
//    physx::PxFilterObjectAttributes attributes1, physx::PxFilterData filterData1,
//    physx::PxPairFlags& pairFlags, const void* /*constantBlock*/, physx::PxU32 /*constantBlockSize*/)
//{
//    // Always allow collision
//    pairFlags = physx::PxPairFlag::eCONTACT_DEFAULT;
//
//    // Enable contact reporting if requested
//    if (filterData0.word2 & PxPairFlag::eNOTIFY_TOUCH_FOUND || filterData1.word2 & PxPairFlag::eNOTIFY_TOUCH_FOUND)
//    {
//        pairFlags |= PxPairFlag::eNOTIFY_TOUCH_FOUND;
//    }
//
//    return physx::PxFilterFlag::eDEFAULT;
//}


void Aftr::GLViewNewModule::loadMap()
{
   this->worldLst = new WorldList(); //WorldList is a 'smart' vector that is used to store WO*'s
   this->actorLst = new WorldList();
   this->netLst = new WorldList();

   //Net messenger client set up
   this->msg = new Messenger;
   this->ForwardIs = new NetMessengerStreamBuffer;
   this->ForwardOs = new NetMessengerStreamBuffer;
   this->BarrelLeftIs = new NetMessengerStreamBuffer;
   this->BarrelLeftOs = new NetMessengerStreamBuffer;
   this->BarrelRightIs = new NetMessengerStreamBuffer;
   this->BarrelRightOs = new NetMessengerStreamBuffer;
   this->BoostIs = new NetMessengerStreamBuffer;
   this->BoostOs = new NetMessengerStreamBuffer;
   this->PitchUpIs = new NetMessengerStreamBuffer;
   this->PitchUpOs = new NetMessengerStreamBuffer;
   this->PitchDownIs = new NetMessengerStreamBuffer;
   this->PitchDownOs = new NetMessengerStreamBuffer;
   this->YawLeftIs = new NetMessengerStreamBuffer;
   this->YawLeftOs = new NetMessengerStreamBuffer;
   this->YawRightIs = new NetMessengerStreamBuffer;
   this->YawRightOs = new NetMessengerStreamBuffer;
   this->StopIs = new NetMessengerStreamBuffer;
   this->StopOs = new NetMessengerStreamBuffer;
   this->StopPitchIs = new NetMessengerStreamBuffer;
   this->StopPitchOs = new NetMessengerStreamBuffer;
   this->StopBarrelIs = new NetMessengerStreamBuffer;
   this->StopBarrelOs = new NetMessengerStreamBuffer;
   this->StopYawIs = new NetMessengerStreamBuffer;
   this->StopYawOs = new NetMessengerStreamBuffer;
   this->DecreaseBoostIs = new NetMessengerStreamBuffer;
   this->DecreaseBoostOs = new NetMessengerStreamBuffer;
   this->NetLaserShot = new NetMessengerStreamBuffer;
   this->ForwardMsg = new NetMoveForward; //instance of move forward with networking added
   this->BarrelRightMsg = new NetBarrelRight; //instance of barrel right with networking added
   this->BarrelLeftMsg = new NetBarrelLeft; //instance of barrel left with networking added
   this->PitchUpMsg = new NetPitchUp; //instance of pitch up with networking added
   this->PitchDownMsg = new NetPitchDown; //instance of pitch down with networking added
   this->YawLeftMsg = new NetYawLeft; //instance of yaw left with networking added
   this->YawRightMsg = new NetYawRight; //instance of yaw right with networking added
   this->BoostMsg = new NetBoost; //instance of boost with networking added
   this->ShootLaserMsg = new NetShootLaser; //instance of shoot laser with networking added
   this->StopMsg = new NetStop; //instance of stop with networking added
   this->StopPitchMsg = new NetStopPitch; //instance of stop pitch with networking added
   this->StopYawMsg = new NetStopYaw; //instance of stop yaw with networking added
   this->StopBarrelMsg = new NetStopBarrel; //instance of stop barrel with networking added


   ManagerOpenGLState::GL_CLIPPING_PLANE( 1000.0 );
   ManagerOpenGLState::GL_NEAR_PLANE( 0.1f );
   ManagerOpenGLState::enableFrustumCulling( false );
   Axes::isVisible = true;
   this->glRenderer->isUsingShadowMapping( false ); //set to TRUE to enable shadow mapping, must be using GL 3.2+
   this->f = PxCreateFoundation(PX_PHYSICS_VERSION, this->a, this->e);
   this->p = PxCreatePhysics(PX_PHYSICS_VERSION, *this->f, physx::PxTolerancesScale::PxTolerancesScale(), false, nullptr);
   physx::PxSceneDesc sc(this->p->getTolerancesScale()); //this can remain being declared just in this class
   //sc.filterShader = physx::PxDefaultSimulationFilterShader;
   sc.filterShader = ::customFilterShader;
   sc.cpuDispatcher = physx::PxDefaultCpuDispatcherCreate(2);
   sc.simulationEventCallback = &this->crashDetector; //this is the callback that will be used to detect collisions
   this->scene = this->p->createScene(sc);
   this->scene->setFlag(physx::PxSceneFlag::eENABLE_ACTIVE_ACTORS, true);
   this->scene->setGravity(physx::PxVec3(0, 0, 0));
   physx::PxMaterial* gMaterial = this->p->createMaterial(0.5f, 0.5f, 0.6f);
   physx::PxRigidStatic* groundPlane = PxCreatePlane(*this->p, physx::PxPlane(0, 0, 1, 0), *gMaterial); //ground plane is placed in here, floating cube means the z here needs to be changed to zero
   PxShape* groundShape = nullptr;
   groundPlane->getShapes(&groundShape, 1);
   PxFilterData groundData;
   groundData.word0 = 0;
   groundData.word1 = 1;
   groundData.word2 = PxPairFlag::eCONTACT_DEFAULT | PxPairFlag::eNOTIFY_TOUCH_FOUND;
   groundShape->setSimulationFilterData(groundData);
   this->scene->addActor(*groundPlane);

   this->cam->setPosition( 15,15,10 );

   //initialize irrklang sound engine
   this->engine = irrklang::createIrrKlangDevice();
   if (this->engine != nullptr) {
       this->theme = this->engine->play2D("../mm/sounds/GameTheme.wav", true, false, true);
       this->theme->setVolume(0.15);
   }
   else {
	   cout << "Could not initialize sound engine" << endl;
   }

   std::string shinyRedPlasticCube( ManagerEnvironmentConfiguration::getSMM() + "/models/cube4x4x4redShinyPlastic_pp.wrl" );
   std::string wheeledCar( ManagerEnvironmentConfiguration::getSMM() + "/models/rcx_treads.wrl" );
   std::string grass( ManagerEnvironmentConfiguration::getSMM() + "/models/grassFloor400x400_pp.wrl" );
   std::string human( ManagerEnvironmentConfiguration::getSMM() + "/models/human_chest.wrl" );
   string spaceship1Path = "../mm/models/Spaceship1/Spaceship.obj";
   string spaceship2Path = "../mm/models/Spaceship2/Spaceship2.obj";
   string spaceship3Path = "../mm/models/Spaceship3/Spaceship3.obj";
   string spaceship4Path = "../mm/models/Spaceship4/Spaceship4.obj";
   
   //SkyBox Textures readily available
   std::vector< std::string > skyBoxImageNames; //vector to store texture paths
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_water+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_dust+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_mountains+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_winter+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/early_morning+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_afternoon+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_cloudy+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_cloudy3+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_day+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_day2+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_deepsun+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_evening+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_morning+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_morning2+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_noon+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/sky_warp+6.jpg" );
   skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/space_Hubble_Nebula+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/space_gray_matter+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/space_easter+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/space_hot_nebula+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/space_ice_field+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/space_lemon_lime+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/space_milk_chocolate+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/space_solar_bloom+6.jpg" );
   //skyBoxImageNames.push_back( ManagerEnvironmentConfiguration::getSMM() + "/images/skyboxes/space_thick_rb+6.jpg" );

   {
      //Create a light
      float ga = 0.1f; //Global Ambient Light level for this module
      ManagerLight::setGlobalAmbientLight( aftrColor4f( ga, ga, ga, 1.0f ) );
      WOLight* light = WOLight::New();
      light->isDirectionalLight( true );
      light->setPosition( Vector( 0, 0, 100 ) );
      //Set the light's display matrix such that it casts light in a direction parallel to the -z axis (ie, downwards as though it was "high noon")
      //for shadow mapping to work, this->glRenderer->isUsingShadowMapping( true ), must be invoked.
      light->getModel()->setDisplayMatrix( Mat4::rotateIdentityMat( { 0, 1, 0 }, 90.0f * Aftr::DEGtoRAD ) );
      light->setLabel( "Light" );
      worldLst->push_back( light );
   }

   {
      //Create the SkyBox
      WO* wo = WOSkyBox::New( skyBoxImageNames.at( 0 ), this->getCameraPtrPtr() );
      wo->setPosition( Vector( 0, 0, 0 ) );
      wo->setLabel( "Sky Box" );
      wo->renderOrderType = RENDER_ORDER_TYPE::roOPAQUE;
      worldLst->push_back( wo );
   }

   { 
      ////Create the infinite grass plane (the floor)
      WO* wo = WO::New( grass, Vector( 1, 1, 1 ), MESH_SHADING_TYPE::mstFLAT );
      wo->setPosition( Vector( 0, 0, 0 ) );
      wo->renderOrderType = RENDER_ORDER_TYPE::roOPAQUE;
      wo->upon_async_model_loaded( [wo]()
         {
            ModelMeshSkin& grassSkin = wo->getModel()->getModelDataShared()->getModelMeshes().at( 0 )->getSkins().at( 0 );
            grassSkin.getMultiTextureSet().at( 0 ).setTexRepeats( 5.0f );
            grassSkin.setAmbient( aftrColor4f( 0.4f, 0.4f, 0.4f, 1.0f ) ); //Color of object when it is not in any light
            grassSkin.setDiffuse( aftrColor4f( 1.0f, 1.0f, 1.0f, 1.0f ) ); //Diffuse color components (ie, matte shading color of this object)
            grassSkin.setSpecular( aftrColor4f( 0.4f, 0.4f, 0.4f, 1.0f ) ); //Specular color component (ie, how "shiney" it is)
            grassSkin.setSpecularCoefficient( 10 ); // How "sharp" are the specular highlights (bigger is sharper, 1000 is very sharp, 10 is very dull)
         } );
      wo->setLabel( "Grass" );
      worldLst->push_back( wo );
   }

   //    { //blender files are a no no

   //      WO* beam = WO::New("../mm/models/laser_beam.glb", Vector(1.0f, 1.0f, 1.0f), MESH_SHADING_TYPE::mstAUTO);
   //      beam->setPosition(Vector(5, 5, 5));
		 //beam->setLabel("Beam");
		 //beam->renderOrderType = RENDER_ORDER_TYPE::roOPAQUE;
   //      beam->upon_async_model_loaded([beam]() {
   //          ModelMeshSkin& skin = beam->getModel()->getModelDataShared()->getModelMeshes().at(0)->getSkins().at(0);
   //          skin.setAmbient(aftrColor4f(0.1f, 0.1f, 0.1f, 1.0f)); //Color of object when it is not in any light
   //          //skin.setDiffuse( aftrColor4f( .1f, .1f, .5f, 1.0f ) ); //Diffuse color components (ie, matte shading color of this object) // Make it blue? Why not?
   //          skin.setSpecular(aftrColor4f(0.4f, 0.4f, 0.4f, 1.0f)); //Specular color component (ie, how "shiney" it is)
   //          skin.setSpecularCoefficient(10);
   //          });
		 //worldLst->push_back(beam);
   //    }
	   

   //Attempt to load in the ship
   {
        this->ship1 = Spaceship::New(spaceship4Path, Vector(1.0f, 1.0f, 1.0f), MESH_SHADING_TYPE::mstAUTO, this->p, this->scene, nullptr, Vector(0, 0, 25));
        this->ship1->setPosition(Vector(0, 0, 25)); //set the position of the model itself
        this->ship1->renderOrderType = RENDER_ORDER_TYPE::roOPAQUE;
        this->ship1->upon_async_model_loaded([this]()
	    {
				vector<ModelMesh*> meshes = this->ship1->getModel()->getModelDataShared()->getModelMeshes();
                for (ModelMesh* mesh : meshes) {
                    vector<ModelMeshSkin>& skins = mesh->getSkins();
                    for (ModelMeshSkin& skin : skins) {
						skin.setAmbient(aftrColor4f(0.1f, 0.1f, 0.1f, 1.0f)); //Color of object when it is not in any light
						skin.setDiffuse(aftrColor4f(.1f, .1f, .5f, 1.0f)); //Diffuse color components (ie, matte shading color of this object) // Make it blue? Why not?
						skin.setSpecular(aftrColor4f(0.4f, 0.4f, 0.4f, 1.0f)); //Specular color component (ie, how "shiney" it is)
						skin.setSpecularCoefficient(10); // How "sharp" are the specular highlights (bigger is sharper, 1000 is very sharp, 10 is very dull)
                    }
                }
	    });
		this->ship1->setLabel("Spaceship1");
		this->worldLst->push_back(this->ship1);
   }

   //try to load in one lazer shot
   //{
   //    WO* laser = WO::New("../mm/models/lasershot/blaster_shot_thin.obj", Vector(1.0f, 1.0f, 1.0f), MESH_SHADING_TYPE::mstAUTO);
   //    laser->setPosition(Vector(5, 5, 5));
   //    laser->setLabel("Blastershot");
   //    laser->renderOrderType = RENDER_ORDER_TYPE::roOPAQUE;
   //    laser->upon_async_model_loaded([laser]() {
   //        ModelMeshSkin& skin = laser->getModel()->getModelDataShared()->getModelMeshes().at(0)->getSkins().at(0);
   //        skin.setAmbient(aftrColor4f(0.1f, 0.1f, 0.1f, 1.0f)); //Color of object when it is not in any light
   //        //skin.setDiffuse( aftrColor4f( .1f, .1f, .5f, 1.0f ) ); //Diffuse color components (ie, matte shading color of this object) // Make it blue? Why not?
   //        skin.setSpecular(aftrColor4f(0.4f, 0.4f, 0.4f, 1.0f)); //Specular color component (ie, how "shiney" it is)
   //        skin.setSpecularCoefficient(10);
   //        });
   //    worldLst->push_back(laser);
   //}

   //{
   //   //Make a sphere
   //   this->moon = WO::New();
   //   MGLIndexedGeometry* mglSphere = MGLIndexedGeometry::New( this->moon );
   //   IndexedGeometrySphereTriStrip* geoSphere = IndexedGeometrySphereTriStrip::New( 3.0f, 12, 12, true, true );
   //   mglSphere->setIndexedGeometry( geoSphere );
   //   this->moon->setModel( mglSphere );
   //   this->moon->setLabel( "Moon" );
   //   this->moon->setPosition( { 15,15,15 } );
   //   this->moon->renderOrderType = RENDER_ORDER_TYPE::roTRANSPARENT;
   //   this->worldLst->push_back( this->moon );

   //   //Place a texture on the sphere, now its a moon
   //   fmt::print( "To the moon...\n" );
   //   Tex tex = *ManagerTex::loadTexAsync( ManagerEnvironmentConfiguration::getSMM() + "/images/moonMap.jpg" );
   //   this->moon->getModel()->getSkin().getMultiTextureSet().at( 0 ) = tex;
   //   this->moon->setPosition( {15,2,10});

   //   //We always want some axes, too!
   //   WO* axes = WOAxesTubes::New( { 15.0f,15.0f,15.0f }, .2f );
   //   axes->setParentWorldObject( this->moon );
   //   axes->setPosition( this->moon->getPosition() ); //match parent position before locking
   //   axes->lockWRTparent(); //makes a joint that "welds" this child rigidly to parent
   //   this->moon->getChildren().push_back( axes );     
   //}

   
   // Let's make a GUI. We create a WOImGui instance, and then use the strategy pattern to
   // submit/subscribe lambdas/std::functions/callbacks (~same thing) to draw our desired widgets.
   // We nestle the callbacks inside a menu to keep everything organized. The menu uses an on/off
   // toggle -- when on, that menu item's corresponding callback will be invoked each frame, when
   // off that callback is not invoked and therefore the corresponding window is not drawn.
   //{//This is for the race gui/HUD
	  // this->gameGui = WOImGui::New(nullptr);
	  // this->gameGui->setLabel("Game Gui");
   //    auto gameGuiFunc = [this]() { this->wo_editor.draw(this->getLastSelectionQuery(), *this->getWorldContainer(), this->getCamera_functor()); };
   //    auto showDemoWindow_ImGui = [this]() { ImGui::ShowDemoWindow(); };
   //    auto showDemoWindow_AftrDemo = [this]() { WOImGui::draw_AftrImGui_Demo(this->gui); };
   //    auto showDemoWindow_ImGuiPlot = [this]() { ImPlot::ShowDemoWindow(); };
	  // auto show_game_gui = [this]() { this->race_gui.draw(this->boost); };

	  // this->gameGui->subscribe_drawImGuiWidget(
		 //  [=, this]() //this is a lambda, the capture clause is in [], the input argument list is in (), and the body is in {}
		 //  {
			//   //We defined the callbacks above, now hook them into the menu labels
			//   //menu.attach("Edit", "Show WO Editor", gameGuiFunc);
			//   //menu.attach("Demos", "Show Default ImGui Demo", showDemoWindow_ImGui);
			//   //menu.attach("Demos", "Show Default ImPlot Demo", showDemoWindow_ImGuiPlot);
			//   //menu.attach("Demos", "Show Aftr ImGui w/ Markdown & File Dialogs", showDemoWindow_AftrDemo);
   //            menu.attach("Race GUI", "Showing Race HUD", show_game_gui, true);
			//   menu.draw(); //The menu.draw() is the entry point for your gui. It is called once per frame to draw the GUI.
		 //  });
	  // this->worldLst->push_back(this->gameGui);
   //}

   {
      this->gui = WOImGui::New( nullptr );
      gui->setLabel( "My Gui" );
      //callbacks -- When the user toggles the checkbox from the menu, call these callbacks:
      
      //This callback shows the WOEditor window. It will be visible when the user
      //selected Menu -> Edit -> Show WO Editor (as linked up below).
      auto woEditFunc = [this]() { this->wo_editor.draw( this->getLastSelectionQuery(), *this->getWorldContainer(), this->getCamera_functor() ); };

      //We will put these demo items under the "Demo" menu
      auto showDemoWindow_ImGui     = [this]() { ImGui::ShowDemoWindow(); };
      auto showDemoWindow_AftrDemo  = [this]() { WOImGui::draw_AftrImGui_Demo(this->gui); };
      auto showDemoWindow_ImGuiPlot = [this]() { ImPlot::ShowDemoWindow(); };
      auto show_moon_orbit_params   = [this]() { this->orbit_gui.draw(); };
      auto show_race_hud = [this]() {this->race_gui.draw(this->boost);};

      this->gui->subscribe_drawImGuiWidget(
         [=,this]() //this is a lambda, the capture clause is in [], the input argument list is in (), and the body is in {}
         {
            //We defined the callbacks above, now hook them into the menu labels
            menu.attach( "Edit", "Show WO Editor", woEditFunc );
            menu.attach( "Demos", "Show Default ImGui Demo", showDemoWindow_ImGui );
            menu.attach( "Demos", "Show Default ImPlot Demo", showDemoWindow_ImGuiPlot );
            menu.attach( "Demos", "Show Aftr ImGui w/ Markdown & File Dialogs", showDemoWindow_AftrDemo );
            menu.attach( "Orbit Gui", "Show Orbit", show_moon_orbit_params, true );
            menu.attach("Race HUD", "Show Race HUD", show_race_hud, true);
            menu.draw(); //The menu.draw() is the entry point for your gui. It is called once per frame to draw the GUI.
         } );
      this->worldLst->push_back( this->gui );
   }
   this->race_gui.setMasterBoost(this->boost);

   createNewModuleWayPoints();
}




void GLViewNewModule::createNewModuleWayPoints()
{
   // Create a waypoint with a radius of 3, a frequency of 5 seconds, activated by GLView's camera, and is visible.
   WayPointParametersBase params(this);
   params.frequency = 5000;
   params.useCamera = true;
   params.visible = true;
   WOWayPointSpherical* wayPt = WOWayPointSpherical::New( params, 3 );
   wayPt->setPosition( Vector( 50, 0, 3 ) );
   worldLst->push_back( wayPt );
}
