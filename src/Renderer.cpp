#include "Renderer.h"
#include <cmath>
#include <sstream>
#include <iomanip>

Renderer::Renderer(sf::RenderTarget& target)
	: m_target(target)
{
	if (m_font.openFromFile("/System/Library/Fonts/Helvetica.ttc")) {
		m_hasFont = true;
	} else {
		m_hasFont = false;
	}
}

void Renderer::renderFps(sf::Clock &timer, size_t size)
{
	if (!m_hasFont) return; // no font available

	const float ms = timer.getElapsedTime().asSeconds() * 1000.f;

	// Format with 1 decimal place
	std::ostringstream oss;
	oss << std::fixed << std::setprecision(3) << ms << " ms";

	sf::Text fpsText(m_font);
	fpsText.setFont(m_font);
	fpsText.setString(oss.str() + "    " + std::to_string(size) + " objects");
	fpsText.setCharacterSize(14);
	fpsText.setFillColor(sf::Color::White);
	fpsText.setPosition({8.f, 8.f});

	m_target.draw(fpsText);
	timer.restart();
}

void Renderer::render(Solver &solver)
{
	// Draw boundary
	// const sf::Vector3f boundary = solver.getBoundary();
	// sf::CircleShape boundary_background{boundary.z};
	// boundary_background.setOrigin({boundary.z, boundary.z});
	// boundary_background.setFillColor(sf::Color::Black);
	// boundary_background.setPosition({boundary.x, boundary.y});
	// boundary_background.setPointCount(128);
	// m_target.draw(boundary_background);

	sf::CircleShape circle{1.f};
	circle.setOrigin({1.f, 1.f});
	circle.setPointCount(32);
	const auto& objects = solver.getObjects();
	for (const auto& obj : objects) 
	{
		sf::Vector2f position = obj.getPosition();
		float radius = obj.getRadius();


		circle.setPosition(position);
		circle.setScale({radius, radius});
		circle.setFillColor(obj.getColor());
		m_target.draw(circle);
	}
}