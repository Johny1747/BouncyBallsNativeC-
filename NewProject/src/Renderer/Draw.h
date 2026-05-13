#pragma once
#include "../Renderer/Renderer.h"
#include "../Graphics/Grid.h"
#include "../Math/Math.h"


// Lets chuck all the draw functions here





namespace Draw 
{
	void DrawGrid(float spacing, float count);
	void DrawLineCube(Math::Vector3 center,float width,float depth);
	void DrawSolidCube(Math::Vector3 center, float width, float depth, float height, Color::MColor color);
	void DrawPlane(Math::Vector3 center, float sizeX, float sizeY, Color::MColor color);
	void DrawCylinder(Math::Vector3 center, float radius, float height, int sideCount, Color::MColor color);
	void DrawSphere(Math::Vector3 center, float radius, Color::MColor color);





}