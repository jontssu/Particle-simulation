#pragma once

#include "stdafx.h"
#include "Particle.h"

class Solver 
{
	public:
		Solver() {}
		~Solver() {}

		Particle& addObject(sf::Vector2f position, float radius);
		inline void setBoundary(sf::Vector2f position, float radius ) { boundary_center = position; boundary_radius = radius; }
		inline void setObjectVelocity(Particle& obj, sf::Vector2f v) { obj.setVelocity(v, step_dt / 8); }

		const std::vector<Particle>& getObjects() const { return objects; }
		inline const sf::Vector3f getBoundary() const { return {boundary_center.x, boundary_center.y, boundary_radius}; }

		inline void toggleGravityUp() { gravity = {0.f, -1000.0f};}
		inline void toggleGravityDown() { gravity = {0.f, 1000.0f};}
		inline void toggleGravityLeft() { gravity = {-1000.0f, 0.f};}
		inline void toggleGravityRight() { gravity = {1000.0f, 0.f};}

		void mousePull(sf::Vector2f pos);
		void mousePush(sf::Vector2f pos);

		void update();

	private:
		float 						window_size		= WindowSize;
		sf::Vector2f 				gravity 		= {0.f, 1000.f};
		sf::Vector2f 				boundary_center = {420.f, 420.f};
		float 						boundary_radius = 100.f;
		std::vector<Particle> 		objects;
		float 						step_dt 		= 1.f / 60.f;
		float 						subSteps 		= 8;
		int							grid_size		= 12;
		std::vector<int>			grid[350][350];

		void applyGravity();
		void applyBoundary();
		void applyBorder();
		void collideCells(int x1, int y1, int x2, int y2);
		void checkCollision();
		void updateObjects(float dt);
};