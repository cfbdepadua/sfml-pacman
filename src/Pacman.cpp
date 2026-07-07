#include <array>
#include <cmath>
#include <SFML/Graphics.hpp>

#include "Headers/Global.hpp"
#include "Headers/Pacman.hpp"
#include "Headers/MapCollision.hpp"

Pacman::Pacman() :
	animation_over(0),
	dead(0),
	direction(0),
	energizer_timer(0),
	freeze_timer(0),
	burst_timer(0),
	position({0, 0}),
	slow_timer(0),
	blood_slow(0)
{
	//I just realized that I already explained everything in the Ghost class.
	//And I don't like to repeat myself.
}

bool Pacman::get_animation_over()
{
	return animation_over;
}

bool Pacman::get_dead()
{
	return dead;
}

unsigned char Pacman::get_direction()
{
	return direction;
}

unsigned short Pacman::get_energizer_timer()
{
	return energizer_timer;
}

unsigned short Pacman::get_freeze_timer()
{
	return freeze_timer;
}

unsigned short Pacman::get_burst_timer()
{
	return burst_timer;
}

void Pacman::set_slow_timer(unsigned short value)
{
	slow_timer = value;
}

void Pacman::set_burst_timer(unsigned short value)
{
	burst_timer = value;
	blood_slow = 1;
}

void Pacman::draw(bool i_victory, sf::RenderTarget& i_target)
{
	unsigned char frame = static_cast<unsigned char>(floor(animation_timer / static_cast<float>(PACMAN_ANIMATION_SPEED)));

	sf::Sprite sprite;

	sf::Texture texture;

	sprite.setPosition(position.x, position.y);

	if (1 == dead || 1 == i_victory)
	{
		if (animation_timer < PACMAN_DEATH_FRAMES * PACMAN_ANIMATION_SPEED)
		{
			animation_timer++;

			texture.loadFromFile("Resources/Images/PacmanDeath" + std::to_string(CELL_SIZE) + ".png");

			sprite.setTexture(texture);
			sprite.setTextureRect(sf::IntRect(CELL_SIZE * frame, 0, CELL_SIZE, CELL_SIZE));

			i_target.draw(sprite);
		}
		else
		{
			//You can only die once.
			animation_over = 1;
		}
	}
	else
	{
		texture.loadFromFile("Resources/Images/Pacman" + std::to_string(CELL_SIZE) + ".png");

		sprite.setTexture(texture);
		sprite.setTextureRect(sf::IntRect(CELL_SIZE * frame, CELL_SIZE * direction, CELL_SIZE, CELL_SIZE));
		
		if(burst_timer > 0){
			sprite.setColor(sf::Color(255, 160, 100));
		}
		else if(slow_timer > 0 && blood_slow){
			sprite.setColor(sf::Color(230, 0, 0));
		}
		else if(slow_timer > 0){
			sprite.setColor(sf::Color(210, 235, 255));
		}

		if (slow_timer == 0){
			blood_slow = 0;
		}

		i_target.draw(sprite);

		if(burst_timer > 0){
			animation_timer = (1 + animation_timer) % (BURST_ANIMATION_FRAMES * BURST_ANIMATION_SPEED);
		}
		else{
			animation_timer = (1 + animation_timer) % (PACMAN_ANIMATION_FRAMES * PACMAN_ANIMATION_SPEED);
		}
	}
}

void Pacman::reset()
{
	animation_over = 0;
	dead = 0;

	direction = 0;

	animation_timer = 0;
	energizer_timer = 0;
	freeze_timer = 0;
	burst_timer = 0;
	slow_timer = 0;
	blood_slow = 0;
}

void Pacman::set_animation_timer(unsigned short i_animation_timer)
{
	animation_timer = i_animation_timer;
}

void Pacman::set_dead(bool i_dead)
{
	dead = i_dead;

	if (1 == dead)
	{
		//Making sure that the animation starts from the beginning.
		animation_timer = 0;
	}
}

void Pacman::set_position(short i_x, short i_y)
{
	position = {i_x, i_y};
}

void Pacman::update(unsigned char i_level, std::array<std::array<Cell, MAP_HEIGHT>, MAP_WIDTH>& i_map)
{
	int step_size = 1;

	unsigned char speed = PACMAN_SPEED;
	if (burst_timer > 0) {
		speed = PACMAN_BURST_SPEED; //Specifications #4 BURST SPEED
	}  
	else if(slow_timer > 0){
		speed = PACMAN_SLOW_SPEED;
	}

	std::array<bool, 4> walls{};
	walls[0] = map_collision(0, 0, speed + position.x, position.y, i_map);
	walls[1] = map_collision(0, 0, position.x, position.y - speed, i_map);
	walls[2] = map_collision(0, 0, position.x - speed, position.y, i_map);
	walls[3] = map_collision(0, 0, position.x, speed + position.y, i_map);

	int next_direction = direction;

	if (1 == sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
	{
		next_direction = 0;
	}

	if (1 == sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
	{
		next_direction = 1;
	}

	if (1 == sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
	{
		next_direction = 2;
	}

	if (1 == sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
	{
		next_direction = 3;
	}

	if (!walls[next_direction]) 
	{ 
		direction = next_direction;
	}

	for (int step = 0; step < speed; step += step_size)  
	{
		int new_x = position.x + (direction == 0) * step_size - (direction == 2) * step_size;
		int new_y = position.y + (direction == 3) * step_size - (direction == 1) * step_size;

		if (!map_collision(0, 0, new_x, new_y, i_map))
		{
			position.x = new_x;
			position.y = new_y;
		}
		else
		{
			break;
		}
	}
	
	if (-CELL_SIZE >= position.x)
	{
		position.x = CELL_SIZE * MAP_WIDTH - step_size;
	}
	else if (CELL_SIZE * MAP_WIDTH <= position.x)
	{
		position.x = step_size - CELL_SIZE;
	}

	//Specifications #4 IF MAP_COLLISION
	if (1 == map_collision(1, 0, position.x, position.y, i_map)) // Pac-Man eats an energizer
	{
		energizer_timer = static_cast<unsigned short>(
			(i_level < 12) ? (ENERGIZER_DURATION - (30 * i_level)) : 180
		);
	}
	else if (1 == map_collision_freeze(position.x, position.y, i_map)) // Pac-Man eats Freeze
	{
		freeze_timer = FREEZE_DURATION;
	}
	else if (1 == map_collision_burst(position.x, position.y, i_map)) // Pac-Man eats Burst
	{
		burst_timer = BURST_DURATION;
	}
	else
	{
		energizer_timer = std::max(0, energizer_timer - 1);
		freeze_timer = std::max(0, freeze_timer - 1);
		slow_timer = std::max(0, slow_timer - 1);
	}
	burst_timer = std::max(0, burst_timer - 1);
	
}

Position Pacman::get_position()
{
	return position;
}