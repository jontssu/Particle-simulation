#pragma once

#include "stdafx.h"
#include "Solver.h"

class Renderer 
{
	public:
		Renderer(sf::RenderTarget& target);
		~Renderer() {}

		void renderFps(sf::Clock& timer, size_t size);
		void render(Solver& solver);

	private:
		sf::RenderTarget& m_target;
		sf::Font m_font;
		bool m_hasFont = false;
};
