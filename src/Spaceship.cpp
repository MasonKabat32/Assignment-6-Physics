#include "Spaceship.h"
#include "GLView.h"
#include "WorldContainer.h"
#include "WO.h"
#include <cmath>

using namespace Aftr;
using namespace physx;
using namespace std;

void Spaceship::onCreate(const std::string& path, const Vector& scale, Aftr::MESH_SHADING_TYPE mst, physx::PxPhysics* p, physx::PxScene* s, physx::PxRigidDynamic* a, Vector pose)
{
	//physx::PxRigidDynamic* a;	
	WO::onCreate(path, scale, mst);
	physx::PxMaterial* gMaterial = p->createMaterial(0.5f, 0.5f, 0.6f);

	//Need to change how the Px shape will be attatched to the model
	physx::PxShape* shape = p->createShape(physx::PxBoxGeometry(4, 5.25, 4), *gMaterial, true); //not the right measurements but correct method for spaceship1

	//need to add in the collision filters
	PxFilterData filterData;
	filterData.word0 = 2; //set the collision group to 1
	filterData.word1 = 1;
	filterData.word2 = PxPairFlag::eCONTACT_DEFAULT | PxPairFlag::eNOTIFY_TOUCH_FOUND;
	shape->setSimulationFilterData(filterData);

	shape->setFlag(physx::PxShapeFlag::eSIMULATION_SHAPE, true); //set the shape to be a simulation shape

	physx::PxTransform t(physx::PxVec3(pose.x, pose.y, pose.z));
	a = p->createRigidDynamic(t);
	a->attachShape(*shape);
	a->userData = this;//this is important, otherwise it’ll be hard to figure out


	s->addActor(*a); //need to get the scene from GLView

	this->actor = a;
}

physx::PxVec3 Spaceship::toPhysX(float x, float y, float z) {
	return PxVec3(x, z, y); // z becomes y, y becomes z
}

void Spaceship::updatePoseFromPhysicsEngine(physx::PxActor* actor)
{
	physx::PxRigidActor* rigid = actor->is<physx::PxRigidActor>();
	physx::PxTransform pose = rigid->getGlobalPose();
	//first create the Pxmatrix
	physx::PxMat44 matrix(pose); //obtain the PxMat44 matrix from the physics actor
	this->setPosition(Vector(pose.p.x, pose.p.y, pose.p.z)); //end updating the model position
	ManagerGLView::getGLView()->getCamera()->setPosition(Vector(pose.p.x, pose.p.y + 15, pose.p.z)); //where the camera should be in relation to the ship

	PxVec3 localCameraOffset(0, 15, 0); //camera 15 units behind the ship

	PxVec3 worldOffset = pose.q.rotate(localCameraOffset);

	PxVec3 cameraWorldPos = pose.p + worldOffset;
	ManagerGLView::getGLView()->getCamera()->setPosition(Vector(cameraWorldPos.x, cameraWorldPos.y, cameraWorldPos.z));

	Vector lookDir = (Vector(pose.p.x, pose.p.y, pose.p.z) - Vector(cameraWorldPos.x, cameraWorldPos.y, cameraWorldPos.z));
	PxVec3 shipUp = pose.q.rotate(PxVec3(0, 0, 1));
	lookDir = lookDir.normalizeMe();
	ManagerGLView::getGLView()->getCamera()->setCameraNormalDirection(Vector(shipUp.x, shipUp.y, shipUp.z));
	ManagerGLView::getGLView()->getCamera()->setCameraLookDirection(lookDir); //End uncommenting here when you are ready to implement this again
	
	float newPose[16];
	for (int i = 0; i < 16; i++) newPose[i] = matrix(i % 4, i / 4);

	this->setDisplayMatrix(Mat4(newPose));
}


Spaceship* Spaceship::New(const std::string& path, const Vector& scale, Aftr::MESH_SHADING_TYPE mst, physx::PxPhysics* p, physx::PxScene* s, physx::PxRigidDynamic* a, Vector pose)
{
	Spaceship* wo = new Spaceship;
	wo->onCreate(path, scale, mst, p, s, a, pose);
	return wo;
}

Spaceship::~Spaceship() //I beleive this calls the destructor from WO
{

}

Spaceship::Spaceship() : IFace(this), WO()
{

}

void Spaceship::MoveForward() {
	PxRigidDynamic* actor = this->getActor();
	PxTransform pose = actor->getGlobalPose();
	PxVec3 forward = pose.q.rotate(PxVec3(0, -1, 0));
	actor->setLinearVelocity(forward * 125.0f); // Apply a force in the forward direction
}

void Spaceship::PitchUp() {
	PxRigidDynamic* actor = this->getActor();
	PxVec3 localXAxis = PxVec3(1, 0, 0); //local x of axis
	PxVec3 worldXAxis = actor->getGlobalPose().q.rotate(localXAxis); //convert to world coordinates
	//actor->addTorque(worldXAxis * 10.f, PxForceMode::eACCELERATION);
	actor->setAngularVelocity(worldXAxis * 2.5); // Apply a torque in the pitch direction
}


void Spaceship::PitchDown() {
	PxRigidDynamic* actor = this->getActor();
	PxVec3 localXAxis = PxVec3(1, 0, 0); //local x of axis
	PxVec3 worldXAxis = actor->getGlobalPose().q.rotate(localXAxis); //convert to world coordinates
	//actor->addTorque(-worldXAxis * 10.f, PxForceMode::eACCELERATION);
	actor->setAngularVelocity(worldXAxis * -2.5); // Apply a torque in the pitch direction
}

void Spaceship::YawLeft() {
	PxRigidDynamic* actor = this->getActor();
	PxVec3 localUpAxis(0, 0, 1);
	PxVec3 worldUpAxis = actor->getGlobalPose().q.rotate(localUpAxis);

	//actor->addTorque(worldUpAxis * 5.f, PxForceMode::eACCELERATION);
	actor->setAngularVelocity(worldUpAxis * 2.5);
}

void Spaceship::YawRight() {
	PxRigidDynamic* actor = this->getActor();
	PxVec3 localUpAxis(0, 0, 1);
	PxVec3 worldUpAxis = actor->getGlobalPose().q.rotate(localUpAxis);

	//actor->addTorque(worldUpAxis * -5.f, PxForceMode::eACCELERATION);
	actor->setAngularVelocity(worldUpAxis * -2.5);
}

void Spaceship::StopPitch() {
	PxRigidDynamic* actor = this->getActor();
	//actor->setAngularDamping(0.9f); //stop the pitch
	actor->setAngularVelocity(PxVec3(0));
}

void Spaceship::StopYaw() {
	PxRigidDynamic* actor = this->getActor();
	//actor->setAngularDamping(0.9f); //stop the yaw
	actor->setAngularVelocity(PxVec3(0));
}

void Spaceship::BarrelLeft() {
	PxRigidDynamic* actor = this->getActor();
	PxVec3 localYAxis = PxVec3(0, 1, 0); //local y of axis
	PxVec3 worldYAxis = actor->getGlobalPose().q.rotate(localYAxis); //convert to world coordinates
	//actor->addTorque(worldYAxis * 10.f, PxForceMode::eACCELERATION);

	actor->setAngularVelocity(worldYAxis * 2.5);
}

void Spaceship::BarrelRight() {
	PxRigidDynamic* actor = this->getActor();
	PxVec3 localYAxis = PxVec3(0, 1, 0); //local y of axis
	PxVec3 worldYAxis = actor->getGlobalPose().q.rotate(localYAxis); //convert to world coordinates
	//actor->addTorque(worldYAxis * -10.f, PxForceMode::eACCELERATION);
	actor->setAngularVelocity(worldYAxis * -2.5);
}

void Spaceship::StopBarrelRoll() {
	PxRigidDynamic* actor = this->getActor();
	//PxVec3 localYAxis(0, 1, 0);
	//PxVec3 worldRollAxis = actor->getGlobalPose().q.rotate(localYAxis);
	//PxVec3 angularVel = actor->getAngularVelocity();
	//float rollSpeed = angularVel.dot(worldRollAxis);
	//PxVec3 rollVelocity = worldRollAxis * rollSpeed;
	//float brakeStrength = 10.0f; // Tune this for faster/slower stops
	//actor->addTorque(-rollVelocity * brakeStrength, PxForceMode::eACCELERATION);
	actor->setAngularVelocity(PxVec3(0));
}

void Spaceship::Boost() {
	PxRigidDynamic* actor = this->getActor();
	if (actor == nullptr) {
		cout << "Actor is null" << endl;
	}
	actor->clearForce();
	PxTransform pose = actor->getGlobalPose();
	PxVec3 forward = pose.q.rotate(PxVec3(0, -1, 0));
	actor->addForce(forward * 300.0f, PxForceMode::eFORCE, true); // Apply a force in the forward direction
}

void Spaceship::Stop() {
	PxRigidDynamic* actor = this->getActor();
	actor->setLinearVelocity(PxVec3(0, 0, 0)); // Stop the ship's linear movement
	actor->setAngularVelocity(PxVec3(0, 0, 0)); // Stop the ship's angular movement
}