#pragma once

#include "stdafx.h"
#include "Solver.h"

class Renderer 
{
	public:
		Renderer(sf::RenderTarget& target);
		~Renderer() {}

		void render(Solver& solver);

	private:
		sf::RenderTarget& m_target;
};
