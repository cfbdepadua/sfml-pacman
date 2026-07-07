#include <array>
#include <chrono>
#include <ctime>
#include <SFML/Graphics.hpp>

#include "Headers/Global.hpp"
#include "Headers/DrawText.hpp"
#include "Headers/Pacman.hpp"
#include "Headers/Ghost.hpp"
#include "Headers/GhostManager.hpp"
#include "Headers/ConvertSketch.hpp"
#include "Headers/DrawMap.hpp"
#include "Headers/MapCollision.hpp"

int main()
{
	//Is the game won?
	bool game_won = 0;

	//Used to make the game framerate-independent.
	unsigned lag = 0;

	unsigned char level = 0;

	//Similar to lag, used to make the game framerate-independent.
	std::chrono::time_point<std::chrono::steady_clock> previous_time;

	//It's not exactly like the map from the original Pac-Man game, but it's close enough.
	std::array<std::string, MAP_HEIGHT> map_sketch = {
		" ################### ",
		" #........#........# ",
		" #o##.###.#.###.##o# ",
		" #.................# ",
		" #.##.#.#####.#.##.# ",
		" #....#...#...#....# ",
		" ####.### # ###.#### ",
		"    #.#   0   #.#    ",
		"#####.# ##=## #.#####",
		"     .  #123#  .     ",
		"#####.# ##### #.#####",
		"    #.#       #.#    ",
		" ####.# ##### #.#### ",
		" #........#........# ",
		" #.##.###.#.###.##.# ",
		" #o.#.....P.....#.o# ",
		" ##.#.#.#####.#.#.## ",
		" #....#...#...#....# ",
		" #.######.#.######.# ",
		" #.................# ",
		" ################### "
	};
	
	std::array<std::string, MAP_HEIGHT> map_sketch_3 = {
		" ################### ",
		" #........#........# ",
		" #o##.###.#.###.##o# ",
		" #........o........# ",
		" #.##.#.#####.#.##.# ",
		" #....#...#...#....# ",
		" ####.### # ###.#### ",
		"    #.#   0   #.#    ",
		"#####.# ##=## #.#####",
		"     .  #123#  .     ",
		"#####.# ##### #.#####",
		"    #.#       #.#    ",
		" ####.# ##### #.#### ",
		" #........#........# ",
		" #.##.###.#.###.##.# ",
		" #o.#.....P.....#.o# ",
		" ##.#.#.#####.#.#.## ",
		" #....#...#...#....# ",
		" #.######.#.######.# ",
		" #........o........# ",
		" ################### "
	};

	std::array<std::string, MAP_HEIGHT> map_sketch_6 = {
		" ################### ",
		" #........#........# ",
		" #o##.###.#.###.##o# ",
		" #........o........# ",
		" #.##.#.#####.#.##.# ",
		" #....#...#...#....# ",
		" ####.### # ###.#### ",
		"    #.#   0   #.#    ",
		"#####.# ##=## #.#####",
		"o    .  #123#  .    o",
		"#####.# ##### #.#####",
		"    #.#       #.#    ",
		" ####.# ##### #.#### ",
		" #........#........# ",
		" #.##.###.#.###.##.# ",
		" #o.#.....P.....#.o# ",
		" ##.#.#.#####.#.#.## ",
		" #....#...#...#....# ",
		" #.######.#.######.# ",
		" #........o........# ",
		" ################### "
	};

	std::array<std::string, MAP_HEIGHT> map_sketch_9 = {
		" ################### ",
		" #........#........# ",
		" #o##.###.#.###.##o# ",
		" #........o........# ",
		" #.##.#.#####.#.##.# ",
		" #....#...#...#....# ",
		" ####o### # ###o#### ",
		"    #.#   0   #.#    ",
		"#####.# ##=## #.#####",
		"o    .  #123#  .    o",
		"#####.# ##### #.#####",
		"    #.#       #.#    ",
		" ####o# ##### #o#### ",
		" #........#........# ",
		" #.##.###.#.###.##.# ",
		" #o.#.....P.....#.o# ",
		" ##.#.#.#####.#.#.## ",
		" #....#...#...#....# ",
		" #.######.#.######.# ",
		" #........o........# ",
		" ################### "
	};

	std::array<std::string, MAP_HEIGHT> map_sketch_12 = { //Specifications #4 MAP_SKETCH_12
		" ################### ",
		" #........#........# ",
		" #b##.###.#.###.##f# ",
		" #........o........# ",
		" #.##.#.#####.#.##.# ",
		" #....#...#...#....# ",
		" ####o### # ###o#### ",
		"    #.#   0   #.#    ",
		"#####.# ##=## #.#####",
		"o    .  #123#  .    o",
		"#####.# ##### #.#####",
		"    #.#       #.#    ",
		" ####o# ##### #o#### ",
		" #........#........# ",
		" #.##.###.#.###.##.# ",
		" #b.#.....P.....#.f# ",
		" ##.#.#.#####.#.#.## ",
		" #....#...#...#....# ",
		" #.######.#.######.# ",
		" #........o........# ",
		" ################### "
	};

	std::array<std::array<Cell, MAP_HEIGHT>, MAP_WIDTH> map{};

	//Initial ghost positions.
	std::array<Position, 4> ghost_positions;

	//SFML thing. Stores events, I think.
	sf::Event event;


	// Game logic resolution (same as before)
	const int LOGICAL_WIDTH = CELL_SIZE * MAP_WIDTH;
	const int LOGICAL_HEIGHT = FONT_HEIGHT + CELL_SIZE * MAP_HEIGHT;

	sf::RenderWindow window(sf::VideoMode::getDesktopMode(), "Pac-Man", sf::Style::Fullscreen);
	window.setVerticalSyncEnabled(true);

	// Render texture where the game will be drawn
	sf::RenderTexture renderTexture;
	renderTexture.create(LOGICAL_WIDTH, LOGICAL_HEIGHT);

	// Prepare the sprite to scale up and draw to screen
	sf::Sprite screenSprite;


	GhostManager ghost_manager;

	Pacman pacman;

	//Generating a random seed.
	srand(static_cast<unsigned>(time(0)));

	map = convert_sketch(map_sketch, ghost_positions, pacman);

	ghost_manager.reset(level, ghost_positions);

	//Get the current time and store it in a variable.
	previous_time = std::chrono::steady_clock::now();

	while (1 == window.isOpen())
	{
		//Here we're calculating the lag.
		unsigned delta_time = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - previous_time).count();

		lag += delta_time;

		previous_time += std::chrono::microseconds(delta_time);

		//While the lag exceeds the maximum allowed frame duration.
		while (FRAME_DURATION <= lag)
		{
			//We decrease the lag.
			lag -= FRAME_DURATION;

			while (1 == window.pollEvent(event))
			{
				switch (event.type)
				{
					case sf::Event::Closed:
					{
						//Making sure the player can close the window.
						window.close();
					}
				}
				
			}

			if (0 == game_won && 0 == pacman.get_dead())
			{
				game_won = 1;

				pacman.update(level, map);

				ghost_manager.update(level, map, pacman);

				//We're checking every cell in the map.
				for (const std::array<Cell, MAP_HEIGHT>& column : map)
				{
					for (const Cell& cell : column)
					{
						if (Cell::Pellet == cell) //And if at least one of them has a pellet.
						{
							game_won = 0; //The game is not yet won.

							break;
						}
					}

					if (0 == game_won)
					{
						break;
					}
				}

				if (1 == game_won)
				{
					pacman.set_animation_timer(0);
				}
			}
			else if (1 == sf::Keyboard::isKeyPressed(sf::Keyboard::Enter)) //Restarting the game.
			{
				game_won = 0;

				if (1 == pacman.get_dead())
				{
					level = 0;
				}
				else
				{
					//After each win we reduce the duration of attack waves and energizers.
					level++;
				}

				if (level >= 0 && level <= 1) //Specification #3
				{
					map = convert_sketch(map_sketch, ghost_positions, pacman);
				}
				else if (level >= 2 && level <= 4)
				{
					map = convert_sketch(map_sketch_3, ghost_positions, pacman);
				}
				else if (level >= 5 && level <= 7)
				{
					map = convert_sketch(map_sketch_6, ghost_positions, pacman);
				}
				else if (level >= 8 && level <= 10)
				{
					map = convert_sketch(map_sketch_9, ghost_positions, pacman);
				}
				else if (level >= 11)	//Specification #4 MAP
				{
					map = convert_sketch(map_sketch_12, ghost_positions, pacman);
				}
				
				ghost_manager.reset(level, ghost_positions);

				pacman.reset();
				
			}
			
			//&& 0 == pacman.get_dead() //so that player may not be able to press next level when dead
			//Specification #1
			if (1 == sf::Keyboard::isKeyPressed(sf::Keyboard::Escape) && 0 == pacman.get_dead())
			{	
				game_won = 1; 
			}


			//I don't think anything needs to be explained here.
			if (FRAME_DURATION > lag)
			{
				renderTexture.clear();

				// Draw your game to the renderTexture instead of window
				if (0 == game_won && 0 == pacman.get_dead()) {
					draw_map(map, renderTexture);
					if (pacman.get_freeze_timer() > 0)
						ghost_manager.drawFREEZE(renderTexture);
					else
						ghost_manager.draw(GHOST_FLASH_START >= pacman.get_energizer_timer(), renderTexture);

					draw_text(0, 0, CELL_SIZE * MAP_HEIGHT, "Level: " + std::to_string(1 + level), renderTexture);
				}
				pacman.draw(game_won, renderTexture);
				if (1 == pacman.get_animation_over()) {
					if (1 == game_won)
						draw_text(1, 0, 0, "Next level!", renderTexture);
					else
						draw_text(1, 0, 0, "Game over", renderTexture);
				}

				renderTexture.display();

				// Scale to fit the screen
				screenSprite.setTexture(renderTexture.getTexture(), true);

				float scaleX = static_cast<float>(window.getSize().x) / LOGICAL_WIDTH;
				float scaleY = static_cast<float>(window.getSize().y) / LOGICAL_HEIGHT;
				float scale = std::min(scaleX, scaleY); // Keep aspect ratio

				screenSprite.setScale(scale, scale);

				// Center it if needed
				float offsetX = (window.getSize().x - LOGICAL_WIDTH * scale) / 2.f;
				float offsetY = (window.getSize().y - LOGICAL_HEIGHT * scale) / 2.f;
				screenSprite.setPosition(offsetX, offsetY);

				window.clear();
				window.draw(screenSprite);
				window.display();

			}
		}
	}
}