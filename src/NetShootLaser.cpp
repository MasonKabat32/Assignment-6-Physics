#include "NetShootLaser.h"
#ifdef AFTR_CONFIG_USE_BOOST 
#include "Vector.h"
#include "WO.h"
#include "GLView.h"
#include "WorldContainer.h"
#include "GLViewNewModule.h"
#include "Spaceship.h"
#include "laser.h"
#include "Model.h"
namespace Aftr {
	NetMsgMacroDefinition(NetShootLaser);

	NetShootLaser::NetShootLaser() {
		//Not sure if I need to do anything here
	}

	NetShootLaser::~NetShootLaser() {
		//Not sure if I need to do anything here
	}

	bool NetShootLaser::toStream(NetMessengerStreamBuffer& os) {
		return true;
	}

	bool NetShootLaser::fromStream(NetMessengerStreamBuffer& is) {
		return true;
	}

	std::string NetShootLaser::toString() const {
		return "";
	}

	void NetShootLaser::onMessageArrived() {
		auto wrldList = ManagerGLView::getGLView()->getWorldContainer();
		auto module = ManagerGLView::getGLView();

		GLViewNewModule* glv = dynamic_cast<GLViewNewModule*>(module);

		if (!glv) {
			std::cout << "Something went wrong with grabbing the container to spawn in a laser\n";
		}

		for (size_t i = 0; i < wrldList->size(); i++) {
			if (wrldList->at(i)->getLabel() == "Spaceship1" || wrldList->at(i)->getLabel() == "Spaceship2") {
				if (glv->ship1 != nullptr && glv->PhysXRunning && glv->shotcount == 0 && glv->ship1laser == nullptr) { //remove the shoutcount check later
					glv->shotcount += 1.0f; //again do not forget to remove this later
					Mat4 ship1matrix = glv->ship1->getDisplayMatrix();
					physx::PxTransform physTransform = glv->ship1->getActor()->getGlobalPose(); //get the global transform of the actual physics actor
					Vector laserPos = glv->getCamera()->getPosition() + (glv->getCamera()->getLookDirection() * 25.0f); //camera look direction translated 20 units forward for laser
					glv->ship1laser = laser::New("../mm/models/lasershot/blaster_shot_thin.obj", Vector(1.0f, 1.0f, 1.0f), MESH_SHADING_TYPE::mstAUTO, glv->p, glv->scene, nullptr, ship1matrix, laserPos, physTransform);
					glv->ship1laser->setDisplayMatrix(ship1matrix); //Uncomment if this plan does not work
					glv->ship1laser->setPosition(laserPos);
					glv->ship1laser->renderOrderType = RENDER_ORDER_TYPE::roOPAQUE;
					glv->ship1laser->upon_async_model_loaded([glv]()
						{
							auto lamGlv = dynamic_cast<GLViewNewModule*>(ManagerGLView::getGLView()); //needed this here to avoid scope issues with the local var glv

							vector<ModelMesh*> meshes = lamGlv->ship1laser->getModel()->getModelDataShared()->getModelMeshes();
							for (ModelMesh* mesh : meshes) {
								vector<ModelMeshSkin>& skins = mesh->getSkins();
								for (ModelMeshSkin& skin : skins) {
									skin.setAmbient(aftrColor4f(0.2f, 0.0f, 0.0f, 1.0f)); //Color of object when it is not in any light
									skin.setDiffuse(aftrColor4f(1.0f, 0.0f, 0.0f, 1.0f)); //Diffuse color components (ie, matte shading color of this object) // Make it blue? Why not?
									skin.setSpecular(aftrColor4f(0.5f, 0.5f, 0.5f, 1.0f)); //Specular color component (ie, how "shiney" it is)
									skin.setSpecularCoefficient(20); // How "sharp" are the specular highlights (bigger is sharper, 1000 is very sharp, 10 is very dull)
								}
							}
						});
					glv->ship1laser->setLabel("ship1lasershot");
					wrldList->push_back(glv->ship1laser);
					cout << "LASER SHOULD HAVE SHOT" << endl;
					if (glv->engine != nullptr) {
						glv->LaserFire = glv->engine->play2D("../mm/sounds/laser_cannon.wav", false, false, true);
						glv->LaserFire->setVolume(0.15);
					}
				}
			}
		}
	}
}
#endif