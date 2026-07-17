#include "world_generator.h"

#include <iostream>
#include <random>

#include "utils/noise.h"
#include "utils/color_utils.h"
#include "worldgen/wind.h"


static std::mt19937 rng(std::random_device{}());
static std::uniform_real_distribution<float> dist(0.0f, 1.0f);

static float RandomFloat(float min, float max)
{
    return min + (max - min) * dist(rng);
}



World WorldGenerator::GenerateGrid(
    int width,
    int height
)
{
    World world;


    float tileSize = 1.0f;


    unsigned int vertexIndex = 0;



    for(int x = 0; x < width; x++)
    {
        for(int z = 0; z < height; z++)
        {

            float noiseValue =
                Noise::Perlin(
                    x * 0.05f,
                    z * 0.05f
                );



            glm::vec3 color =
                ColorUtils::TerrainColor(
                    noiseValue
                );



            float xpos = x;
            float zpos = z;



            // =========================
            // Terrain
            // =========================

            world.vertices.push_back(
            {
                {xpos,0,zpos},
                color
            });


            world.vertices.push_back(
            {
                {xpos + tileSize,0,zpos},
                color
            });


            world.vertices.push_back(
            {
                {xpos + tileSize,0,zpos + tileSize},
                color
            });


            world.vertices.push_back(
            {
                {xpos,0,zpos + tileSize},
                color
            });



            world.indices.push_back(vertexIndex + 0);
            world.indices.push_back(vertexIndex + 1);
            world.indices.push_back(vertexIndex + 2);

            world.indices.push_back(vertexIndex + 2);
            world.indices.push_back(vertexIndex + 3);
            world.indices.push_back(vertexIndex + 0);


            vertexIndex += 4;



            // =========================
            // Grass
            // =========================

            if(noiseValue > 0.25f)
            {

                int grassAmount = 40;


                for(int i = 0; i < grassAmount; i++)
                {

                    GrassInstance instance;



                    // position

                    instance.position =
                    {
                        x + RandomFloat(0.05f,0.95f),
                        0.0f,
                        z + RandomFloat(0.05f,0.95f)
                    };



                    // random facing

                    instance.rotation = 45.0f;
                        // RandomFloat(
                        //     0.0f,
                        //     6.283185f
                        // );



                    // size variation

                    instance.scale =
                        RandomFloat(
                            0.8f,
                            1.2f
                        );



                    // grass color

                    instance.color =
                    {
                        0.1f,
                        RandomFloat(0.5f,0.8f),
                        0.1f
                    };



                    // large scale wind direction

                    instance.windOffset =
                        Wind::Direction(
                            instance.position.x,
                            instance.position.z
                        );



                    // convert noise -1..1 into 0..1

                    instance.windStrength =
                    (
                        Wind::Map(
                            instance.position.x,
                            instance.position.z
                        )
                        + 1.0f
                    )
                    *
                    0.5f;



                    world.grassInstances.push_back(
                        instance
                    );

                }

            }

        }

    }


    return world;
}