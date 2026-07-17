#version 330 core

layout(location = 0) in vec3 aPos;

layout(location = 1) in vec3 instancePos;
layout(location = 2) in float rotation;
layout(location = 3) in float scale;
layout(location = 4) in vec3 instanceColor;


out vec3 color;


uniform mat4 view;
uniform mat4 projection;

uniform float time;



const float perlin_wind_speed = 0.55;
const float perlin_wind_scale = 0.12;
const float grass_flutter_speed = 3.5;



/*
    Main wind direction
*/
const vec3 windDirection =
    vec3(1.0, 0.0, 0.0);



/*
    Overall wind strength
*/
const float windStrength = 2.45;



float random(vec2 p)
{
    return fract(
        sin(
            dot(
                p,
                vec2(127.1,311.7)
            )
        )
        *
        43758.5453123
    );
}



float noise(vec2 p)
{
    vec2 i = floor(p);
    vec2 f = fract(p);


    float a = random(i);
    float b = random(i + vec2(1,0));
    float c = random(i + vec2(0,1));
    float d = random(i + vec2(1,1));


    vec2 u =
        f*f*(3.0-2.0*f);


    return mix(
        mix(a,b,u.x),
        mix(c,d,u.x),
        u.y
    );
}



float fbm(vec2 p)
{
    float value = 0.0;

    float amplitude = 0.5;


    for(int i = 0; i < 5; i++)
    {
        value +=
            noise(p)
            *
            amplitude;


        p *= 2.0;

        amplitude *= 0.5;
    }


    return value;
}



void main()
{
    vec3 pos =
        aPos *
        scale;



    /*
        Blade height

        6 segments:
        total height = 0.9
    */

    float height =
        clamp(
            aPos.y / 0.9,
            0.0,
            1.0
        );



    /*
        Random blade rotation
    */

    float c =
        cos(rotation);

    float s =
        sin(rotation);


    pos.xz =
        mat2(
            c,-s,
            s,c
        )
        *
        pos.xz;



    /*
        World coordinates
    */

    vec2 world =
        instancePos.xz;



    /*
        Wind direction vector
    */

    vec2 windFlow =
        normalize(
            windDirection.xz
        );



    /*
        Move Perlin noise with wind
    */

    vec2 windOffset =
        windFlow *
        time *
        perlin_wind_speed;



    /*
        Large scale wind strength variation
    */

    float strengthNoise =
        fbm(
            world * perlin_wind_scale
            -
            windOffset
        );


    strengthNoise =
        strengthNoise * 2.0 - 1.0;



    float localStrength =
        windStrength *
        (
            1.0 +
            strengthNoise * 0.35
        );



    /*
        Small wind direction variation
    */

    float directionNoise =
        fbm(
            world * 0.18
            -
            windOffset * 0.5
        );


    directionNoise =
        directionNoise * 2.0 - 1.0;



    float windAngle =
        directionNoise *
        0.25;



    vec3 baseWind =
        normalize(
            windDirection
        );



    vec3 localWind =
        vec3(
            baseWind.x * cos(windAngle)
            -
            baseWind.z * sin(windAngle),

            0.0,

            baseWind.x * sin(windAngle)
            +
            baseWind.z * cos(windAngle)
        );


    localWind =
        normalize(
            localWind
        );



    /*
        Progressive bend curve

        Root:
        fixed

        Tip:
        maximum movement
    */

    float curve =
        height *
        height *
        height;



    vec3 bendDirection =
        normalize(
            vec3(
                localWind.x,
                0.0,
                localWind.z
            )
        );



    pos +=
        bendDirection
        *
        curve
        *
        localStrength
        *
        0.45;



    /*
        Small leaf flutter
    */

    float flutter =
        sin(
            time * grass_flutter_speed
            +
            world.x * 3.0
            +
            world.y * 3.0
        )
        *
        0.025
        *
        height;



    vec3 flutterDirection =
        normalize(
            vec3(
                -localWind.z,
                0.0,
                localWind.x
            )
        );



    pos +=
        flutterDirection
        *
        flutter;



    /*
        World position
    */

    pos += instancePos;



    color =
        instanceColor;



    gl_Position =
        projection *
        view *
        vec4(
            pos,
            1.0
        );
}