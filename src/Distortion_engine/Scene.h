#pragma once

#include <list>
#include <vector>
#include <iostream>

#include "Lib2D/Drawable.h"
#include "Lib2D/Color.h"

class Wall;
class Entity;

class Scene : public Drawable
{
	struct SceneLimite
	{
		Vector2f point;
		Vector2f normal;
		void TryCollide(Entity* entity);
	};

private:
	std::vector<Wall*> m_AllWall;
	std::list<Entity*> m_AllEntity;
	std::vector<Entity*> m_EntityToDestroy;
	std::vector<Entity*> m_EntityToAdd;

	std::string m_SceneName;

	Vector2f m_Gravity = { 0,0 };
	float m_InertieCoef = 0;

	bool isSceneLimited = false;
	std::vector<SceneLimite> m_SceneLimites;
	void CheckSceneLimites();

	void Update(float DeltaTime);
	void FixedUpdate(float fixedDeltaTime);
	void DoCollide();
	void Draw(Window*)override;

protected:
	Scene(std::string sceneName);
	bool m_SceneCompleted = false;

	virtual void OnInitialize() {}
	virtual void OnUpdate() {}
	virtual void OnEnd() {}

public:
	/// <summary>
	/// Creat a new Engine entity 
	/// </summary>
	/// <param name="zAxis">tell in wich order draw the entity, default -1 : after the last created entity</param>
	/// <returns></returns>
	template<typename T>
	T* NewEntity(Vector2f position, Vector2f size, std::string texturPath, int zAxis = -1);

	/// <summary>
	/// Creat a new Engine entity 
	/// </summary>
	/// <param name="zAxis">tell in wich order draw the entity, default -1 : after the last created entity</param>
	/// <returns></returns>
	template<typename T>
	T* NewEntity(Vector2f position, float radius, std::string texturPath, int zAxis = -1);

	template<typename T>
	T* GetEntity();

	template<typename T>
	std::vector<T*> GetAllEntity();

	void RemoveEntity(Entity* entityToRemove, std::vector<Entity*>& vector);
	void RemoveEntity(Entity* entityToRemove, std::list<Entity*>& vector);

	/// <summary>
	/// if texturPath is empty creat a color rectangle
	/// </summary>
	void CreatWall(Vector2f topLeft, Vector2f size, std::string texturPath, Color color = Color::White, float restitutionCoef = 1.0f);

	void SetGravity(Vector2f newGravity = { 0.f,981.f }) { m_Gravity = newGravity; }
	void SetInertie(float newInertie) { m_InertieCoef = newInertie; }
	void SetIsSceneLimited(bool newState);
	~Scene();

	friend class SceneManager;
	friend class Application;
};

#include "Scene.inl"

