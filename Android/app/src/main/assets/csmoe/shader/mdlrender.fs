#ifdef GL_ES
precision mediump float;
#endif

uniform sampler2D texDiffuseMap;
#ifdef CSO_ENV
uniform samplerCube texEnvMap;
uniform vec4 glowColor;
#endif

varying vec2 vTexCoord;
varying vec4 vColor;
#ifdef CSO_ENV
varying vec3 vReflect;
#endif

void main()
{
    vec4 texColor = texture2D(texDiffuseMap, vTexCoord);
    vec4 outColor = texColor * vColor;
#ifdef CSO_ENV
    vec4 envColor = textureCube(texEnvMap, vReflect);
    outColor.rgb += envColor.rgb * glowColor.rgb * 0.35;
#endif
    gl_FragColor = outColor;
}
