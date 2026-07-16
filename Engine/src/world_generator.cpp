#include "world_generator.h"

#include <random>


World WorldGenerator::GenerateGrid(
    int width,
    int height
)
{
    World world;


    std::random_device rd;
    std::mt19937 generator(rd());

    std::uniform_real_distribution<float> randomColor(0.0f, 1.0f);


    float tileSize = 0.8f;
    float spacing = 1.0f;


    unsigned int vertexIndex = 0;


    for(int x = 0; x < width; x++)
    {
        for(int z = 0; z < height; z++)
        {

            float xpos = x * spacing;
            float zpos = z * spacing;


            glm::vec3 color(
                randomColor(generator),
                randomColor(generator),
                randomColor(generator)
            );


            world.vertices.push_back(
                {
                    {xpos,0,zpos},
                    color
                }
            );


            world.vertices.push_back(
                {
                    {xpos + tileSize,0,zpos},
                    color
                }
            );


            world.vertices.push_back(
                {
                    {xpos + tileSize,0,zpos + tileSize},
                    color
                }
            );


            world.vertices.push_back(
                {
                    {xpos,0,zpos + tileSize},
                    color
                }
            );


            // first triangle
            world.indices.push_back(vertexIndex + 0);
            world.indices.push_back(vertexIndex + 1);
            world.indices.push_back(vertexIndex + 2);


            // second triangle
            world.indices.push_back(vertexIndex + 2);
            world.indices.push_back(vertexIndex + 3);
            world.indices.push_back(vertexIndex + 0);


            vertexIndex += 4;

        }
    }


    return world;
}