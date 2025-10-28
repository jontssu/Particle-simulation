#include "Solver.h"

Particle &Solver::addObject(sf::Vector2f position, float radius)
{
	int gridx = position.x / grid_size;
	int gridy = position.y / grid_size;
	Particle newParticle = Particle(position, radius, gridx, gridy, objects.size());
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

		if (pos.x < obj.getRadius() || pos.x + obj.getRadius() > window_size) 
		{
			if (pos.x < obj.getRadius())
				npos.x = obj.getRadius();
			if (pos.x + obj.getRadius() > WindowSize)
				npos.x = WindowSize - obj.getRadius();
			obj.setPosition(npos);
			obj.setVelocity(dx, 1.0f);
		}
		if (pos.y < obj.getRadius() || pos.y + obj.getRadius() > window_size) 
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

void Solver::collideCells (int x1, int y1, int x2, int y2) {
    for (int id_1 : grid[x1][y1])
	{
        Particle& obj_1 = objects[id_1];
        for (int id_2 : grid[x2][y2])
		{
            if (id_1 == id_2) continue;

            Particle& obj_2 = objects[id_2];
            sf::Vector2f v = obj_1.getPosition() - obj_2.getPosition();
            float dist = sqrt(v.x * v.x + v.y * v.y);
            float min_dist = obj_1.getRadius() + obj_2.getRadius();
            if (dist < min_dist)
			{
                sf::Vector2f n = v / dist; // Normalize
                float delta = 0.5f * (min_dist - dist);
                // Larger particle moves less
                obj_1.setPosition(obj_1.getPosition() + n * 0.5f * delta);
                obj_2.setPosition(obj_2.getPosition() - n * 0.5f * delta);
            }
        }
    }
}

// void Solver::checkCollision() 
// {
// 	int num_objects = objects.size();	
// 	for (int i = 0; i < num_objects; i++)
// 	{
// 		Particle& obj_1 = objects[i];
// 		for (int j = 0; j < num_objects; j++)
// 		{
// 			if (i == j) continue;
// 			Particle& obj_2 = objects[j];
// 			sf::Vector2f v = obj_1.getPosition() - obj_2.getPosition();
// 			float dist = sqrt(v.x * v.x + v.y * v.y);
// 			float min_dist = obj_1.getRadius() + obj_2.getRadius();
// 			if (dist < min_dist) 
// 			{
// 				sf::Vector2f n = v / dist; // normalize
// 				float total_mass = obj_1.getRadius() * obj_1.getRadius() + obj_2.getRadius() * obj_2.getRadius();
// 				float mass_ratio = (obj_1.getRadius() * obj_1.getRadius()) / total_mass;
// 				float delta = 0.5f * (min_dist - dist);

// 				obj_1.setPosition(obj_1.getPosition() + (n * (1 - mass_ratio) * delta));
// 				obj_2.setPosition(obj_2.getPosition() - (n * mass_ratio * delta));
// 			}
// 		}
// 	}
// }

void Solver::checkCollision()
{
    int num_cells = window_size / grid_size;
    int dx[] = {1, 1, 0, 0, -1};
    int dy[] = {0, 1, 0, 1, 1};
    for (int i = 0; i < num_cells; i++)
	{
        for (int j = 0; j < num_cells; j++)
		{
            if (!grid[i][j].size())
				continue;

            for (int k = 0; k < 5; k++)
			{
            	int nx = i + dx[k], ny = j + dy[k];
                if (nx < 0 || ny < 0 || nx >= num_cells || ny >= num_cells)
					continue;

                collideCells(i, j, nx, ny);
            }
        }
	}
}

// void Solver::updateObjects(float dt)
// {
// 	for (auto &obj : objects)
// 		obj.update(dt);
// }

void Solver::updateObjects(float dt)
{
	int num_cells = window_size / grid_size;
	
	for (auto& obj : objects)
	{
		// Get OLD grid coordinates (stored in particle)
		int cur_gridx = obj.getGridX();
		int cur_gridy = obj.getGridY();
		
		// Update particle physics
		obj.update(dt);
		
		// Calculate NEW grid coordinates
		int new_gridx = static_cast<int>(obj.getPosition().x / grid_size);
		int new_gridy = static_cast<int>(obj.getPosition().y / grid_size);
		
		// Clamp to valid bounds
		new_gridx = std::max(0, std::min(new_gridx, num_cells - 1));
		new_gridy = std::max(0, std::min(new_gridy, num_cells - 1));
		
		// Only update grid if cell changed
		if (cur_gridx != new_gridx || cur_gridy != new_gridy)
		{
			// Remove from old cell (safe with bounds check)
			auto& old_cell = grid[cur_gridx][cur_gridy];
			auto pos = std::find(old_cell.begin(), old_cell.end(), obj.getId());
			if (pos != old_cell.end()) {
				old_cell.erase(pos);
			}
			
			// Add to new cell
			grid[new_gridx][new_gridy].push_back(obj.getId());
		}
		
		// Update stored grid coordinates in particle
		obj.setGridX(new_gridx);
		obj.setGridY(new_gridy);
	}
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
		checkCollision();
		applyBorder();
		updateObjects(substep_dt);
	}
}