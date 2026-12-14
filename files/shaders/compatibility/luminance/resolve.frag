#version 120

#include "lib/luminance/constants.glsl"

varying vec2 uv;
uniform sampler2D luminanceSceneTex;
uniform sampler2D prevLuminanceSceneTex;

uniform float osg_DeltaFrameTime;
uniform bool resetExposure;

void main()
{
    float prevLum = texture2D(prevLuminanceSceneTex, vec2(0.5, 0.5)).r;
    float currLum = texture2D(luminanceSceneTex, vec2(0.5, 0.5)).r;

    float avgLum = exp2((currLum * logLumRange) + minLog);
    float deltaTime = max(osg_DeltaFrameTime, 0.0);
    float blend = 1.0 - exp(-deltaTime * hdrExposureTime);
    gl_FragColor.r = resetExposure ? avgLum : mix(max(prevLum, epsilon), avgLum, blend);
}
