#version 330 core


layout(location = 0) in vec3 aPos;

layout(location = 1) in vec3 instancePos;
layout(location = 2) in float rotation;
layout(location = 3) in float scale;
layout(location = 4) in vec3 instanceColor;
layout(location = 5) in vec2 instanceWind;
layout(location = 6) in float instanceWindStrength;


out vec3 color;


uniform mat4 view;
uniform mat4 projection;

uniform float time;



float random(vec2 p)
{
    return fract(
        sin(dot(p, vec2(12.9898,78.233)))
        *
        43758.5453
    );
}



void main()
{
    vec3 pos = aPos * scale;



    /*
        Rotate blade first.

        This keeps blade variation,
        but wind stays in world space.
    */

    float c = cos(rotation);
    float s = sin(rotation);

    mat2 rot =
        mat2(
            c, -s,
            s,  c
        );

    pos.xz = rot * pos.xz;



    /*
        Height factor.

        Root = 0
        Tip  = 1
    */

    float height =
        clamp(
            aPos.y / 0.6,
            0.0,
            1.0
        );



    /*
        Slow gust.

        Avoids fast shaking.
    */

    float gust =
        0.8 +
        0.2 *
        sin(
            time * 0.25
            +
            instancePos.x * 0.05
            +
            instancePos.z * 0.05
        );



    /*
        Wind strength.

        Only bends upper parts.
    */

    float bend =
        instanceWindStrength
        *
        gust
        *
        height
        *
        0.8;



    /*
        Apply world wind direction.

        All blades now move together.
    */

    pos.x += instanceWind.x * bend;

    pos.z += instanceWind.y * bend;



    /*
        Move into world.
    */

    pos += instancePos;



    color = instanceColor;



    gl_Position =
        projection *
        view *
        vec4(
            pos,
            1.0
        );
}