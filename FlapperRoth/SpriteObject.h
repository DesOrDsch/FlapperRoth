#ifndef SPRITEOBJECT_H
#define SPRITEOBJECT_H
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <string>

class SpriteObject {



private:
	sf::Vector2f position;
	sf::Vector2f size;
	sf::Vector2f velocity;
	float rotationalVelocity;
	sf::Angle rotation;
	std::string imageLocation;
	sf::Image image;
	sf::Texture texture;
	sf::Sprite sprite;

public:

	/*
	//  Default constructor for a SpriteObject
	*/
	SpriteObject();
	

	/*
	//  Constructor for a SpriteObject
	//
	//  @param position - The position of an object given as a Vector2F
	//  @param size - The size of an object
	//  @param velocity - the velocity of the object given as a Vector2f
	//  @param rotationalVelocity - the rotation given in degrees per frame (0, 360)
	//  @param rotation - rotation given in degress (0, 360)
	//  @param imageLocation - The filepath of the image
	*/
	SpriteObject(sf::Vector2f position, sf::Vector2f velocity, sf::Angle, float rotationalVelocity, std::string imageLocation);

	/*
	//  Gets the position of the object
	*/
	sf::Vector2f getPositon();

	/*
	//  Gets the size of the object
	*/
	sf::Vector2f getSize();

	/*
	//  Gets the velocity of the object
	*/
	sf::Vector2f getVelocity();

	/*
	//  Gets the rotation of the object
	*/
	sf::Angle getRotation();

	/*
	//  Gets the rotational velocity of the object
	*/
	float getRotationalVelocity();

	void setRotationalVelocity(float newRotationalVelocity);

	void setRotation(sf::Angle newRotation);

	/*
	//  Gets the position of the object
	*/
	std::string getImageLocation();

	sf::Sprite& getSprite();

	void setVelocity(sf::Vector2f newVelocity);

	void setPosition(sf::Vector2f newPosition);

	bool updateObject();

	void scaleObject(sf::Vector2f scale);

};

#endif

