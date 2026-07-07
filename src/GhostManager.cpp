#include <array>
#include <cmath>
#include <SFML/Graphics.hpp>

#include "Headers/Global.hpp"
#include "Headers/Pacman.hpp"
#include "Headers/Ghost.hpp"
#include "Headers/GhostManager.hpp"

GhostManager::GhostManager() :
	current_wave(0),
	wave_timer(LONG_SCATTER_DURATION),
	ghosts({Ghost(0), Ghost(1), Ghost(2), Ghost(3)})
{

}

void GhostManager::draw(bool i_flash, sf::RenderTarget& i_target)
{
	for (Ghost& ghost : ghosts)
	{
		ghost.draw(i_flash, i_target);
	}
}

void GhostManager::drawFREEZE( sf::RenderTarget& i_target)
{
	for (Ghost& ghost : ghosts)
	{
		ghost.drawFREEZE(i_target);
	}
}

void GhostManager::reset(unsigned char i_level, const std::array<Position, 4>& i_ghost_positions) //default //its called reset because when you restart the game this is what you get.
{
	current_wave = 0;

	wave_timer = static_cast<unsigned short>(LONG_SCATTER_DURATION);

	for (unsigned char a = 0; a < 4; a++)
	{
		ghosts[a].set_position(i_ghost_positions[a].x, i_ghost_positions[a].y);
	}

	for (Ghost& ghost : ghosts)
	{
		//We use the blue ghost to get the location of the house and the red ghost to get the location of the exit.
		ghost.reset(ghosts[2].get_position(), ghosts[0].get_position());
	}
}

void GhostManager::update(unsigned char i_level, std::array<std::array<Cell, MAP_HEIGHT>, MAP_WIDTH>& i_map, Pacman& i_pacman)
{
	if (0 == i_pacman.get_energizer_timer()) //We won't update the wave timer when Pacman is energized.
	{
		if (0 == wave_timer)
		{
			if (7 > current_wave)
			{
				current_wave++;
			
				if (i_level == 0) //specification #2 
				{

				}
				else if (i_level == 1)
				{
					ghosts[0].switch_mode();
				}
				else if (i_level == 2)
				{
					ghosts[0].switch_mode();
					ghosts[1].switch_mode();
				}
				else if (i_level == 3)
				{
					ghosts[0].switch_mode();
					ghosts[1].switch_mode();
					ghosts[2].switch_mode();
				}
				else {
					ghosts[0].switch_mode();
					ghosts[1].switch_mode();
					ghosts[2].switch_mode();
					ghosts[3].switch_mode();
				}
			}

			//I took the rules from the website.
			if (1 == current_wave % 2)
			{
				wave_timer = CHASE_DURATION;
			}
			else if (2 == current_wave)
			{
				wave_timer = static_cast<unsigned short>(LONG_SCATTER_DURATION);
			}
			else
			{
				wave_timer = static_cast<unsigned short>(SHORT_SCATTER_DURATION);
			}
		}
		else
		{
			wave_timer--;
		}
	}
	for (Ghost& ghost : ghosts)
	{
		ghost.update(i_level, i_map, ghosts[0], i_pacman);
		//i_pacman.set_slow_timer(ghost.get_slow_timer());  // This shit doesn't work
		/*if (ghost.pacman_collision(i_pacman.get_position())){ // but this does
			if(i_pacman.get_freeze_timer() > 0){
				i_pacman.set_slow_timer(SLOW_DURATION);
			}
		}*/
    }
}