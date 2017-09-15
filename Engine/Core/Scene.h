#ifndef SCENE_H
#define SCENE_H

namespace Vault{
	class Scene{
	public:
		Scene(){}
		virtual ~Scene(){}

		virtual bool Initialize() = 0;
		virtual void Destroy() = 0;
	};
}

#endif //!SCENE_H