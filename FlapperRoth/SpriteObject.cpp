
#include "SpriteObject.h"
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>



SpriteObject::SpriteObject() : sprite(texture) {
	SpriteObject::position = sf::Vector2f(0, 0);
	SpriteObject::velocity = sf::Vector2f(0, 0);
	SpriteObject::rotationalVelocity = 0;
	SpriteObject::rotation = sf::Angle(sf::degrees(0));
	SpriteObject::imageLocation = "Images/Error.png";
	SpriteObject::texture.loadFromFile(imageLocation);
	sprite = sf::Sprite(texture);
	sprite.setPosition(position);
}

SpriteObject::SpriteObject(sf::Vector2f position, sf::Vector2f velocity, sf::Angle, float rotationalVelocity, std::string imageLocation) : sprite(texture) {
	SpriteObject::position = position;
	SpriteObject::velocity = velocity;
	SpriteObject::rotationalVelocity = rotationalVelocity;
	SpriteObject::rotation = rotation;
	SpriteObject::imageLocation = imageLocation;
	SpriteObject::image = sf::Image(imageLocation);
	SpriteObject::texture.loadFromFile(imageLocation);
	sprite = sf::Sprite(texture);
	sprite.setPosition(position);
}

sf::Vector2f SpriteObject::getPositon()
{
	return position;
}

sf::Vector2f SpriteObject::getSize()
{
	return size;
}

sf::Vector2f SpriteObject::getVelocity()
{
	return velocity;
}

sf::Angle SpriteObject::getRotation()
{
	return rotation;
}

float SpriteObject::getRotationalVelocity()
{
	return rotationalVelocity;
}


void SpriteObject::setRotationalVelocity(float newRotationalVelocity)
{
	rotationalVelocity = newRotationalVelocity;
}

void SpriteObject::setRotation(sf::Angle newRotation)
{
	rotation = newRotation;
	sprite.setRotation(newRotation);
}

std::string SpriteObject::getImageLocation()
{
	return imageLocation;
}

sf::Sprite& SpriteObject::getSprite()
{
	return sprite;
}

void SpriteObject::setVelocity(sf::Vector2f newVelocity)
{
	velocity = newVelocity;
}

void SpriteObject::setPosition(sf::Vector2f newPosition)
{
	position = newPosition;
	sprite.setPosition(newPosition);
}

bool SpriteObject::updateObject()
{
	sprite.move(velocity);
	position = (position + velocity);
	rotation = rotation + sf::Angle(sf::degrees(rotationalVelocity));
	sprite.rotate(sf::degrees(rotationalVelocity));
	return true;
}

void SpriteObject::scaleObject(sf::Vector2f scale) {
	sprite.setScale(scale);
}


