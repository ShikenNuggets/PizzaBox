#include "PhysicsEngine.h"

#include <algorithm>

#include <collision/ContactManifold.h>
#include <constraint/ContactPoint.h>

#include "AABB.h"
#include "Script/Script.h"
#include "Tools/Debug.h"

using namespace PizzaBox;

Vector3 PhysicsEngine::gravity(0.0f, -9.81f, 0.0f);
std::vector<Rigidbody*> PhysicsEngine::rbs;
std::vector<Collider*> PhysicsEngine::cols;
rp3d::CollisionWorld* PhysicsEngine::world = nullptr;
float PhysicsEngine::updatesPerSecond = 120.0f;
std::vector<CollisionPair> PhysicsEngine::currentCollisions;

bool PhysicsEngine::Initialize(){
	world = new rp3d::CollisionWorld();

	return true;
}

void PhysicsEngine::Destroy(){
	rbs.clear();
	rbs.shrink_to_fit();

	cols.clear();
	cols.shrink_to_fit();

	delete world;
	world = nullptr;

	currentCollisions.clear();
}

void PhysicsEngine::RegisterRigidbody(Rigidbody* rb_){
	_ASSERT(rb_ != nullptr);
	rbs.push_back(rb_);
}

void PhysicsEngine::RegisterCollider(Collider* col_){
	_ASSERT(col_ != nullptr);
	cols.push_back(col_);

	if(!col_->isTrigger){
		col_->externalBody = world->createCollisionBody(SetupTransform(col_->GetGameObject()));
		if(col_->GetGameObject()->IsStatic()){
			col_->externalBody->setType(rp3d::BodyType::STATIC);
		} else{
			col_->externalBody->setType(rp3d::BodyType::DYNAMIC);
		}
	}
	
	//if(col_->isTrigger){
	//	col_->externalBody->setIsActive(false); //TODO - etc
	//}
}

void PhysicsEngine::UnregisterRigidbody(Rigidbody* rb_){
	_ASSERT(rb_ != nullptr);
	rbs.erase(std::remove(rbs.begin(), rbs.end(), rb_), rbs.end());
}

void PhysicsEngine::UnregisterCollider(Collider* col_){
	_ASSERT(col_ != nullptr);
	cols.erase(std::remove(cols.begin(), cols.end(), col_), cols.end());

	if(col_->externalBody != nullptr){
		world->destroyCollisionBody(col_->externalBody);
		col_->externalBody = nullptr;
	}

	for(auto& c : currentCollisions){
		if(c.obj1 == col_->GetGameObject() || c.obj2 == col_->GetGameObject()){
			c.obj1 = nullptr;
			c.obj2 = nullptr;
		}
	}

	currentCollisions.erase(std::remove_if(currentCollisions.begin(), currentCollisions.end(), [](CollisionPair& cp){
		return (cp.obj1 == nullptr) || (cp.obj2 == nullptr);
	}), currentCollisions.end());
}

void PhysicsEngine::Update(const float deltaTime_){
	//Make sure that deltaTime is positive
	_ASSERT(deltaTime_ >= 0.0f);

	for(Collider* col : cols){
		col->PreUpdate();
	}

	for(Rigidbody* rb : rbs){
		rb->Update(deltaTime_);
	}

	//We haven't checked any collision pairs this frame so set everything to 
	for(auto& c : currentCollisions){
		c.checkedThisFrame = false;
	}
	
	CollisionCallback info;
	world->testCollision(&info);

	for(auto collision : info.collisions){
		auto b1 = collision.body1;
		auto b2 = collision.body2;

		GameObject* go1 = nullptr;
		GameObject* go2 = nullptr;

		for(Collider* col : cols){
			if(col->externalBody == b1){
				go1 = col->GetGameObject();
			}else if(col->externalBody == b2){
				go2 = col->GetGameObject();
			}

			if(go1 != nullptr && go2 != nullptr){
				break;
			}
		}

		if(go1 == nullptr || go2 == nullptr){
			Debug::LogError("Unregistered components are somehow colliding!", __FILE__, __LINE__);
			continue;
		}

		bool foundCollision = false;
		for(auto& v : currentCollisions){
			if(v == CollisionPair(go1, go2)){
				//This collision is still happening
				foundCollision = true;
				UpdateCollisionPair(go1, go2, collision);
				
				Vector3 normal = Vector3(collision.normal.x, collision.normal.y, collision.normal.z);
				Vector3 contactPoint1;

				rp3d::ContactPoint* cp1 = collision.contactPoint;
				int count = 0;
				while (cp1 != nullptr) {
					contactPoint1 += Vector3(cp1->getLocalPointOnShape1().x, cp1->getLocalPointOnShape1().y, cp1->getLocalPointOnShape1().z);
					cp1 = cp1->getNext();
					count++;
				}
				contactPoint1 /= static_cast<float>(count);

				float penDepth = static_cast<float>(collision.contactPoint->getPenetrationDepth());

				PenetrationEjection(go1, go2);

				if(!go1->IsStatic()){
					auto rb = go1->GetComponent<Rigidbody>();
					if(rb != nullptr){
						rb->HandleCollision(deltaTime_, normal, go2, contactPoint1, penDepth);
					}
				}

				if(!go2->IsStatic()){
					auto rb = go2->GetComponent<Rigidbody>();
					if(rb != nullptr){
						rb->HandleCollision(deltaTime_, normal, go1, contactPoint1, penDepth);
					}
				}
			}
		}

		if(!foundCollision){
			AddCollisionPair(go1, go2, collision);
		}
	}

	for(const auto& c : currentCollisions){
		if(!c.checkedThisFrame){
			RemoveCollisionPair(c.obj1, c.obj2);
		}
	}
}

std::vector<RaycastInfo> PhysicsEngine::Raycast(const Vector3& start_, const Vector3& end_){
	std::vector<RaycastInfo> infos;

	rp3d::Ray ray = rp3d::Ray(rp3d::Vector3(start_.x, start_.y, start_.z), rp3d::Vector3(end_.x, end_.y, end_.z));
	rp3d::RaycastInfo in;

	for(Collider* col : cols){
		if(!col->GetEnable()){
			continue;
		}

		if(col->externalBody->raycast(ray, in)){
			infos.push_back(PizzaBox::RaycastInfo(
				Vector3(in.worldPoint.x, in.worldPoint.y, in.worldPoint.z),
				Vector3(in.worldNormal.x, in.worldNormal.y, in.worldNormal.z),
				in.hitFraction, col->GetGameObject()
			));
		}
	}

	return infos;
}

void PhysicsEngine::SetGravity(const Vector3& vec){
	gravity = vec;
}

rp3d::Transform PhysicsEngine::SetupTransform(const GameObject* go_){
	const Vector3& objectPos = go_->GetTransform()->GlobalPosition();
	const Quaternion& objectRot = go_->GetTransform()->GlobalRotationQuat();

	rp3d::Vector3 pos(objectPos.x, objectPos.y, objectPos.z);
	rp3d::Quaternion rot(objectRot.x, objectRot.y, objectRot.z, objectRot.w);
	return rp3d::Transform(pos, rot);
}

void PhysicsEngine::AddCollisionPair(GameObject* go1_, GameObject* go2_, const ContactInformation& contactInfo_){
	CollisionPair pair = CollisionPair(go1_, go2_);

	for(const auto& cp : currentCollisions){
		if(cp == pair){
			return;
		}
	}

	pair.checkedThisFrame = true;
	currentCollisions.push_back(pair);

	Vector3 normal = Vector3::Zero();

	auto rp3dNormal = contactInfo_.normal;
	normal = Vector3(rp3dNormal.x, rp3dNormal.y, rp3dNormal.z).Normalized();

	auto scripts = go1_->GetComponents<Script>();
	for(Script* s : scripts){
		s->RegisterCollisionEnter(CollisionInfo(go2_, normal));
	}

	scripts = go2_->GetComponents<Script>();
	for(Script* s : scripts){
		s->RegisterCollisionEnter(CollisionInfo(go1_, normal));
	}
}

void PhysicsEngine::UpdateCollisionPair(GameObject* go1_, GameObject* go2_, const ContactInformation& contactInfo_){
	CollisionPair pair = CollisionPair(go1_, go2_);
	
	for(auto& cp : currentCollisions){
		if(cp == pair){
			cp.checkedThisFrame = true;

			Vector3 normal = Vector3::Zero();

			auto rp3dNormal = contactInfo_.normal;
			normal = Vector3(rp3dNormal.x, rp3dNormal.y, rp3dNormal.z).Normalized();

			auto scripts = go1_->GetComponents<Script>();
			for(Script* s : scripts){
				s->RegisterCollisionStay(CollisionInfo(go2_, normal));
			}

			scripts = go2_->GetComponents<Script>();
			for(Script* s : scripts){
				s->RegisterCollisionStay(CollisionInfo(go1_, normal));
			}
		}
	}
}

void PhysicsEngine::RemoveCollisionPair(GameObject* go1_, GameObject* go2_){
	CollisionPair pair = CollisionPair(go1_, go2_);
	bool handleCollisionExit = false;

	for(const auto& cp : currentCollisions){
		if(cp == pair){
			handleCollisionExit = true;
			break;
		}
	}

	currentCollisions.erase(std::remove(currentCollisions.begin(), currentCollisions.end(), pair), currentCollisions.end());

	if(handleCollisionExit){
		auto scripts = go1_->GetComponents<Script>();
		for(Script* s : scripts){
			s->RegisterCollisionExit(go2_);
		}

		scripts = go2_->GetComponents<Script>();
		for(Script* s : scripts){
			s->RegisterCollisionExit(go1_);
		}
	}
}

void PhysicsEngine::PenetrationEjection(GameObject* go1_, GameObject* go2_){
	/*bool penetrationEjected = true;
	int counter = 200;

	while(penetrationEjected){ //Continue going until the objects are no longer colliding
		penetrationEjected = false;
		counter--;
		if(counter <= 0){
			Debug::Log("Penetration ejection timed out!", __FILE__, __LINE__);
			break;
		}

		CollisionCallback info;
		world->testCollision(&info);

		for(auto collision : info.collisions){
			auto b1 = collision.body1;
			auto b2 = collision.body2;

			GameObject* go1 = nullptr;
			GameObject* go2 = nullptr;

			for(Collider* col : cols){
				if(col->externalBody == b1){
					go1 = col->GetGameObject();
				} else if(col->externalBody == b2){
					go2 = col->GetGameObject();
				}

				if(go1 != nullptr && go2 != nullptr){
					break;
				}
			}

			if(go1 == nullptr || go2 == nullptr){
				Debug::LogError("Unregistered components are somehow colliding!", __FILE__, __LINE__);
				continue;
			}

			if((go1 == go1_ && go2 == go2_) || (go1 == go2_ && go2 == go1_)){
				Vector3 normal = Vector3(collision.normal.x, collision.normal.y, collision.normal.z);
				float penDepth = static_cast<float>(collision.contactPoint->getPenetrationDepth());

				auto rb = go1->GetComponent<Rigidbody>();
				if(rb != nullptr && !go1->IsStatic()){
					//Move Objects outside of each other
					if(go2->IsStatic()){
						go1->Translate(normal * penDepth);
					}else{
						//Only 0.5f since it happens to both objects
						go1->Translate(normal * (0.5f * penDepth));
					}
				}

				rb = go2->GetComponent<Rigidbody>();
				if(rb != nullptr && !go2->IsStatic()){
					//Move Objects outside of each other
					if(go1->IsStatic()){
						go2->Translate(normal * penDepth);
					} else{
						//Only 0.5f since it happens to both objects
						go2->Translate(normal * (0.5f * penDepth));
					}
				}

				go1->GetComponent<Collider>()->PreUpdate();
				go2->GetComponent<Collider>()->PreUpdate();
				penetrationEjected = true;
				break;
			}
		}
	}
	*/

	//This controls who moves or doesnt
	float staticModifier = 0.5f;

	//If both objects are static leave
	if (go1_->IsStatic() && go2_->IsStatic())
		return;

	//If neither is static, this defaults to 0.5f and each takes half the movement, otherwise only one object is ejected
	if (go2_->IsStatic)
		staticModifier = 1.0f;
	else if (go1_->IsStatic())
		staticModifier = -1.0f;


	Collider* c1 = go1_->GetComponent<Collider>();
	Collider* c2 = go2_->GetComponent<Collider>();
	Vector3 c1Pos = go1_->GlobalPosition() + c1->offset;
	Vector3 c2Pos = go2_->GlobalPosition() + c2->offset;

	AABB c1Box = AABB(c1Pos, go1_->GetScale());
	AABB c2Box = AABB(c2Pos, go2_->GetScale());

	if (c1Box.upper.x > c2Box.lower.x && c1Box.lower.x < c2Box.upper.x) {
		//Find the smallest difference in opposing bounds
		float diff = c1Box.upper.x - c2Box.lower.x;
		if (fabs(diff) > fabs(c1Box.lower.x - c2Box.upper.x)) {
			diff = c2Box.lower.x - c2Box.upper.x;
		}
		//Translate away from eachother based on bounds, if one object is static it should only push one if neither are then both move the half difference
		if (staticModifier > 0)
			go1_->Translate(diff * staticModifier, 0.0f, 0.0f);
		if (staticModifier < 0.9f)
			go2_->Translate(diff * fabs(staticModifier), 0.0f, 0.0f);

		if (c1Box.upper.y > c2Box.lower.y && c1Box.lower.y < c2Box.upper.y) {
			//Repeat for Y axis
			diff = c1Box.upper.y - c2Box.lower.y;
			if (fabs(diff) > fabs(c1Box.lower.y - c2Box.upper.y)) {
				diff = c2Box.lower.y - c2Box.upper.y;
			}
			if (staticModifier > 0)
				go1_->Translate(0.0f, diff * staticModifier, 0.0f);
			if (staticModifier < 0.9f)
				go2_->Translate(0.0f, diff * fabs(staticModifier), 0.0f);

			if (c1Box.upper.z > c2Box.lower.z && c1Box.lower.z < c2Box.upper.z) {
				//Repeat for Z axis
				diff = c1Box.upper.z - c2Box.lower.z;
				if (fabs(diff) > fabs(c1Box.lower.z - c2Box.upper.z)) {
					diff = c2Box.lower.z - c2Box.upper.z;
				}
				if (staticModifier > 0)
					go1_->Translate(0.0f, 0.0f, diff * staticModifier);
				if (staticModifier < 0.9f)
					go2_->Translate(0.0f, 0.0f, diff * fabs(staticModifier));

			}
		}
	}
}