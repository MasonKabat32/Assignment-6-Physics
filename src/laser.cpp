#include "laser.h"

#include "GLView.h"
#include "WorldContainer.h"
#include "WO.h"
#include <cmath>
#include "Spaceship.h"

using namespace Aftr;
using namespace physx;
using namespace std;

void laser::onCreate(const std::string& path, const Vector& scale, Aftr::MESH_SHADING_TYPE mst, physx::PxPhysics* p, physx::PxScene* s, physx::PxRigidDynamic* a, Mat4 pose, Vector position, PxTransform actorPose) {
	WO::onCreate(path, scale, mst);
	physx::PxMaterial* gMaterial = p->createMaterial(0.5f, 0.5f, 0.6f);
	// Create a shape for the laser
	physx::PxShape* shape = p->createShape(PxCapsuleGeometry(1.4f, 0.1f), *gMaterial, true); //originally was the other way around
	// Set collision filters come back to this once you have collision detection for the lasers
	//PxFilterData filterData;
	//filterData.word0 = 3; // Set the collision group to 3
	//filterData.word1 = 1;
	//filterData.word2 = PxPairFlag::eCONTACT_DEFAULT | PxPairFlag::eNOTIFY_TOUCH_FOUND;
	//shape->setSimulationFilterData(filterData);
	shape->setFlag(physx::PxShapeFlag::eSIMULATION_SHAPE, true); // Set the shape to be a simulation shape

	//Need to spawn this in front of the ship
	//Vector position = pose.getPosition();


	//Gonna try a new method here

	PxVec3 forward = actorPose.q.rotate(PxVec3(0, -1, 0)); //forward direction of the ship
	forward.normalize();

	float offset = 10.0f; //laser will be 10 units in front of the ship

	PxVec3 spawnPos = actorPose.p + forward * offset; //actual position of the laser when it spawns


	PxQuat capsuleAlign(PxPi / 2, PxVec3(0, 1, 0));

	PxQuat laserRot = actorPose.q * capsuleAlign; //rotate the laser to be aligned with the ship's forward direction

	PxTransform laserPose(spawnPos, laserRot); //final PxTransform for the laser actor


	a = p->createRigidDynamic(laserPose);
	a->attachShape(*shape);
	a->userData = this; // Important for identifying the actor later
	physx::PxRigidBodyExt::updateMassAndInertia(*a, 1.0f);
	a->setActorFlag(physx::PxActorFlag::eDISABLE_GRAVITY, true);       // No gravity
	a->setRigidBodyFlag(physx::PxRigidBodyFlag::eENABLE_CCD, true);

	a->setLinearVelocity(forward * 2.0f);

	s->addActor(*a); // Add the actor to the scene
	this->actor = a;
	this->spawnTime = chrono::steady_clock::now(); // Record the time the laser was spawned
	this->done = false; // need to reset this flag as well when a new laser spawns in
}

laser::laser() : IFace(this), WO() {}

laser::~laser() {}


void laser::updatePoseFromPhysicsEngine(physx::PxActor* actor) { //should be good in here now
	physx::PxRigidActor* rigid = actor->is<physx::PxRigidActor>();
	physx::PxTransform pose = rigid->getGlobalPose();
	//first create the Pxmatrix
	physx::PxMat44 matrix(pose); //obtain the PxMat44 matrix from the physics actor
	this->setPosition(Vector(pose.p.x, pose.p.y, pose.p.z)); //update the laser shot model position
	float newPose[16];
	for (int i = 0; i < 16; i++) newPose[i] = matrix(i % 4, i / 4);

	this->setDisplayMatrix(Mat4(newPose)); //update the display matrix with the new pose

	// Check if we need to despawn the laser shot
	auto now = chrono::steady_clock::now();
	chrono::duration<float> elapsed = now - this->spawnTime;

	if (elapsed.count() >= this->limit) {
		if (this->actor) {
			this->actor->getScene()->removeActor(*this->actor); // Remove the actor from the scene
			this->actor = nullptr;
		}

		//now take care of the model itself
		auto container = ManagerGLView::getGLView()->getWorldContainer(); //get the world container that has all the models
		for (size_t i = 0; i < container->size(); i++) {
			auto mod = container->at(i);
			if (mod->getID() == this->getID()) {
				container->eraseViaWOptr(mod); //remove the model from the world container making it invisible not deleted
				this->done = true; //signal that the laser shot is done
				break;
			}
		}
	}

}

laser* laser::New(const std::string& path, const Vector& scale, Aftr::MESH_SHADING_TYPE mst, physx::PxPhysics* p, physx::PxScene* s, physx::PxRigidDynamic* a, Mat4 pose, Vector position, PxTransform actorPose) {
	laser* wo = new laser;
	wo->onCreate(path, scale, mst, p, s, a, pose, position, actorPose);
	return wo;
}

void laser::update(physx::PxScene* s) { //may just need to get rid of

}