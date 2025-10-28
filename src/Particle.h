#pragma once

#include "stdafx.h"

class Particle
{
	public:
		Particle() = default;
		Particle(sf::Vector2f position, float radius, int gridx, int gridy, int id);
		~Particle() {}

		inline void accelerate(sf::Vector2f accel) { m_acceleration += accel; }
		inline void setVelocity(sf::Vector2f v, float dt) { m_position_last = m_position - (v * dt); }
		inline void setPosition(sf::Vector2f pos) { m_position = pos; }
		inline void addVelocity(sf::Vector2f v, float dt) { m_position_last -= v * dt; }
		inline void setColor(const sf::Color& color) { m_color = color; }
		inline void setGridX(int x) { gridx = x; }
		inline void setGridY(int y) { gridy = y; }

		inline const sf::Vector2f getVelocity() const { return m_position - m_position_last; }
		inline const sf::Vector2f& getPosition() const { return m_position; }
		inline const float getRadius() const { return m_radius; }
		inline const sf::Color& getColor() const { return m_color; }
		inline const int getGridX() const { return gridx; }
		inline const int getGridY() const { return gridy; }
		inline const int getId() const { return id; }

		void update(float dt);

	private:
		sf::Vector2f m_position;
		sf::Vector2f m_position_last;
		sf::Vector2f m_acceleration;
		sf::Color	m_color = sf::Color::White;
		float m_radius = 10.f;
		int gridx = 0;
		int gridy = 0;
		int id = 0;
};