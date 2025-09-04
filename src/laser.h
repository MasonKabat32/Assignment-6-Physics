#pragma once
#include <PxPhysicsAPI.h>
#include "GLView.h"
#include <chrono>
#include "WO.h"

using namespace Aftr;
using namespace std;
class laser : public WO {
public:
	virtual void updatePoseFromPhysicsEngine(physx::PxActor* actor);
	static laser* New(const std::string& path, const Vector& scale, Aftr::MESH_SHADING_TYPE mst, physx::PxPhysics* p, physx::PxScene* s, physx::PxRigidDynamic* a, Mat4 pose, Vector position, physx::PxTransform actorPose);
	virtual ~laser();
	//physx::PxVec3 toPhysX(float x, float y, float z);
	physx::PxRigidDynamic* getActor() { return actor; }
	float limit = 3.0f;
	chrono::steady_clock::time_point spawnTime; //will be the time the laser spawned
	void update(physx::PxScene* s);
	bool done = false; //used to signal back to the main loop that the laser needs to be reset

protected:
	laser();
	physx::PxRigidDynamic* actor = nullptr;
	virtual void onCreate(const std::string& path, const Vector& scale, Aftr::MESH_SHADING_TYPE mst, physx::PxPhysics* p, physx::PxScene* s, physx::PxRigidDynamic* a, Mat4 pose, Vector position, physx::PxTransform actorPose);
};
