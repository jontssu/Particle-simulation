#include "Renderer.h"

Renderer::Renderer(sf::RenderTarget& target)
	: m_target(target)
{
}

void Renderer::render(Solver &solver)
{
	// Draw boundary
	const sf::Vector3f boundary = solver.getBoundary();
	sf::CircleShape boundary_background{boundary.z};
	boundary_background.setOrigin({boundary.z, boundary.z});
	boundary_background.setFillColor(sf::Color::Black);
	boundary_background.setPosition({boundary.x, boundary.y});
	boundary_background.setPointCount(128);
	m_target.draw(boundary_background);

	sf::CircleShape circle{1.f};
	circle.setPointCount(32);
	const auto& objects = solver.getObjects();
	for (const auto& obj : objects) 
	{
		sf::Vector2f position = obj.getPosition();
		float radius = obj.getRadius();


		circle.setPosition(position);
		circle.setScale({radius, radius});
		circle.setFillColor(sf::Color::Cyan);
		m_target.draw(circle);
	}
}