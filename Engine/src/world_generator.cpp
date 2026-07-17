#include "world_generator.h"

#include <iostream>
#include <random>

#include "utils/noise.h"
#include "utils/color_utils.h"
#include "worldgen/wind.h"



static std::mt19937 rng(std::random_device{}());

static std::uniform_real_distribution<float> dist(0.0f,1.0f);



static float RandomFloat(float min,float max)
{
    return min + (max-min)*dist(rng);
}




static glm::vec3 GrassColor(
    float x,
    float z
)
{
    /*
        Large grass color patches
    */

    float large =
        Noise::Perlin(
            x * 0.25f,
            z * 0.25f
        );



    /*
        Small local variation
    */

    float detail =
        Noise::Perlin(
            x * 2.0f,
            z * 2.0f
        );



    float value =
        large * 0.75f +
        detail * 0.25f;



    value =
        (value + 1.0f)
        *
        0.5f;



    glm::vec3 dark =
    {
        0.03f,
        0.20f,
        0.025f
    };


    glm::vec3 mid =
    {
        0.10f,
        0.45f,
        0.05f
    };


    glm::vec3 bright =
    {
        0.35f,
        0.70f,
        0.10f
    };



    glm::vec3 color;



    if(value < 0.5f)
    {
        color =
            glm::mix(
                dark,
                mid,
                value * 2.0f
            );
    }
    else
    {
        color =
            glm::mix(
                mid,
                bright,
                (value - 0.5f) * 2.0f
            );
    }



    /*
        Stable random blade variation

        Same position =
        same color every generation
    */

    float variation =
        glm::fract(
            sin(
                glm::dot(
                    glm::vec2(x,z),
                    glm::vec2(
                        12.9898f,
                        78.233f
                    )
                )
            )
            *
            43758.5453f
        );



    /*
        Small brightness variation
    */

    float brightness =
        0.85f +
        variation * 0.1f;



    color *= brightness;



    return color;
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

                int grassAmount = 400;



                for(int i = 0; i < grassAmount; i++)
                {

                    GrassInstance instance;


                    float max_grass_offset = 0.5f;
                    instance.position =
                    {
                        x + RandomFloat(0.5f - max_grass_offset,0.5f + max_grass_offset),
                        0.0f,
                        z + RandomFloat(0.5f - max_grass_offset,0.5f + max_grass_offset)
                    };



                    /*
                        Random facing
                    */

                    float maxRandomAngleMagnitude = 10.0f;


                    instance.rotation =
                        45.0f
                        +
                        RandomFloat(
                            -maxRandomAngleMagnitude,
                             maxRandomAngleMagnitude
                        );



                    /*
                        Size variation
                    */

                    instance.scale =
                        RandomFloat(
                            0.8f,
                            1.2f
                        );



                    /*
                        Perlin grass color
                        + random variation
                    */

                    instance.color =
                        GrassColor(
                            instance.position.x,
                            instance.position.z
                        );



                    /*
                        Wind data
                    */

                    instance.windOffset =
                        Wind::Direction(
                            instance.position.x,
                            instance.position.z
                        );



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