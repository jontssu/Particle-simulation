#include "Particle.h"

Particle::Particle(sf::Vector2f position, float radius, int gridx, int gridy, int id)
	: m_position(position)
	, m_position_last(position)
	, m_acceleration({10.f, 10.f})
	, m_radius(radius)
	, gridx(gridx)
	, gridy(gridy)
	, id(id)
{
}

void Particle::update(float dt)
{
	sf::Vector2f displacement = m_position - m_position_last;
	m_position_last = m_position;
	m_position = m_position + displacement + m_acceleration * (dt * dt);
	m_acceleration = {}; // reset

	gridx = m_position.x / 12;
	gridy = m_position.y / 12;
}