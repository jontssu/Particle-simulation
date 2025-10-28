#include "Solver.h"

Particle &Solver::addObject(sf::Vector2f position, float radius)
{
	Particle newParticle = Particle(position, radius);
	return objects.emplace_back(newParticle);
}

void Solver::applyGravity()
{
	for (auto &obj : objects)
		obj.accelerate(gravity);
}

// void Solver::applyBoundary()
// {
// 	for (auto& obj : objects) 
// 	{	
// 		const sf::Vector2f r = boundary_center - obj.getPosition();
// 		const float dist = sqrt(r.x * r.x + r.y * r.y);
// 		if (dist > boundary_radius - obj.getRadius())
// 		{
// 			const sf::Vector2f n = r / dist;
// 			const sf::Vector2f perp = {-n.y, n.x};
// 			const sf::Vector2f vel = obj.getVelocity();
// 			obj.setPosition(boundary_center - n * (boundary_radius - obj.getRadius()));
// 			obj.setVelocity(2.f * (vel.x * perp.x + vel.y * perp.y) * perp - vel, 1.f);
// 		}
// 	}
// }

void Solver::applyBorder() 
{
	for (auto& obj : objects) 
	{
		const float dampening = 0.75f;
		const sf::Vector2f pos = obj.getPosition();
		sf::Vector2f npos = obj.getPosition();
		sf::Vector2f vel = obj.getVelocity();
		sf::Vector2f dy = {vel.x * dampening, -vel.y};
		sf::Vector2f dx = {-vel.x , vel.y * dampening};

		if (pos.x < obj.getRadius() || pos.x + obj.getRadius() > WindowSize) 
		{
			if (pos.x < obj.getRadius())
				npos.x = obj.getRadius();
			if (pos.x + obj.getRadius() > WindowSize)
				npos.x = WindowSize - obj.getRadius();
			obj.setPosition(npos);
			obj.setVelocity(dx, 1.0f);
		}
		if (pos.y < obj.getRadius() || pos.y + obj.getRadius() > WindowSize) 
		{
			if (pos.y < obj.getRadius())
				npos.y = obj.getRadius();
			if (pos.y + obj.getRadius() > WindowSize)
				npos.y = WindowSize - obj.getRadius();
			obj.setPosition(npos);
			obj.setVelocity(dy, 1.0f);
		}
		
	}
}

void Solver::checkCollision() 
{
	int num_objects = objects.size();	
	for (int i = 0; i < num_objects; i++)
	{
		Particle& obj_1 = objects[i];
		for (int j = 0; j < num_objects; j++)
		{
			if (i == j) continue;
			Particle& obj_2 = objects[j];
			sf::Vector2f v = obj_1.getPosition() - obj_2.getPosition();
			float dist = sqrt(v.x * v.x + v.y * v.y);
			float min_dist = obj_1.getRadius() + obj_2.getRadius();
			if (dist < min_dist) 
			{
				sf::Vector2f n = v / dist; // normalize
				float total_mass = obj_1.getRadius() * obj_1.getRadius() + obj_2.getRadius() * obj_2.getRadius();
				float mass_ratio = (obj_1.getRadius() * obj_1.getRadius()) / total_mass;
				float delta = 0.5f * (min_dist - dist);

				obj_1.setPosition(obj_1.getPosition() + (n * (1 - mass_ratio) * delta));
				obj_2.setPosition(obj_2.getPosition() - (n * mass_ratio * delta));
			}
		}
	}
}


void Solver::updateObjects(float dt)
{
	for (auto &obj : objects)
		obj.update(dt);
}

void Solver::mousePull(sf::Vector2f pos)
{
	for (Particle& obj : objects) 
	{
		sf::Vector2f dir = pos - obj.getPosition();
		float dist = sqrt(dir.x * dir.x + dir.y * dir.y);
		obj.accelerate(dir * std::max(0.0f, 10.f * (120 - dist)));
	}
}

void Solver::mousePush(sf::Vector2f pos)
{
	for (Particle& obj : objects) 
	{
		sf::Vector2f dir = pos - obj.getPosition();
		float dist = sqrt(dir.x * dir.x + dir.y * dir.y);
		obj.accelerate(dir * std::min(0.0f, -10.f * (120 - dist)));
	}
}

void Solver::update()
{
	float substep_dt = step_dt / subSteps;
	for (int i = 0; i < subSteps; i++)
	{
		applyGravity();
		// applyBoundary();
		applyBorder();
		checkCollision();
		updateObjects(substep_dt);
	}
}