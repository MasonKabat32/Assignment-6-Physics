#pragma once
#include "PxPhysicsAPI.h"
#include "GLView.h"

#include "WO.h"



using namespace Aftr;

class Spaceship : public WO {
public:
	virtual void updatePoseFromPhysicsEngine(physx::PxActor* actor);
	static Spaceship* New(const std::string& path, const Vector& scale, Aftr::MESH_SHADING_TYPE mst, physx::PxPhysics* p, physx::PxScene* s, physx::PxRigidDynamic* a, Vector pose);
	virtual ~Spaceship();
	void MoveForward(); //this will be controlled by the w key
	void PitchUp();		//these will be controlled by the arrow keys
	void PitchDown();
	void YawLeft();
	void YawRight();
	void StopPitch();
	void StopYaw();
	void BarrelLeft();
	void BarrelRight();
	void StopBarrelRoll();
	void Boost();
	void Stop(); //just a function to stop all movement of the ship
	physx::PxVec3 toPhysX(float x, float y, float z);
	physx::PxRigidDynamic* getActor() { return actor; }

protected:
	Spaceship();
	physx::PxRigidDynamic* actor = nullptr;
	virtual void onCreate(const std::string& path, const Vector& scale, Aftr::MESH_SHADING_TYPE mst, physx::PxPhysics* p, physx::PxScene* s, physx::PxRigidDynamic* a, Vector pose);
};


//class CollisionCallback : public physx::PxSimulationEventCallback { //callback used to detect collisions in the physx scene
//public:
//	void onContact(const physx::PxContactPairHeader& pairHeader, const physx::PxContactPair* pairs, const physx::PxU32 nbPairs) override {
//		collision = true;
//	}
//
//	void onTrigger(physx::PxTriggerPair* pairs, physx::PxU32 count) override {} //unused functions but they need to be implemented
//	void onConstraintBreak(physx::PxConstraintInfo* constraints, physx::PxU32 count) override {}
//	void onWake(physx::PxActor** actors, physx::PxU32 count) override {}
//	void onSleep(physx::PxActor** actors, physx::PxU32 count) override {}
//	void onAdvance(const physx::PxRigidBody* const*, const physx::PxTransform*, const physx::PxU32) override {}
//
//	bool collision = false;
//};
