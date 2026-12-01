#ifdef GL_ES
precision highp float;
#endif

attribute vec4 vaPosition;
attribute vec3 vaNormal;
attribute vec2 vaTexCoord;

uniform mat4 muWVP;
uniform vec4 boneMat[MAX_BONE_REG];
uniform vec4 texOffset;
uniform vec4 colorMix;
uniform vec4 lightInfo;
uniform vec4 dLightDir;
uniform vec4 worldEye;

varying vec2 vTexCoord;
varying vec4 vColor;
#ifdef CSO_ENV
varying vec3 vReflect;
#endif

void main()
{
    int boneIdx = int(vaPosition.w) * 3;
    vec4 localPos = vec4(vaPosition.xyz, 1.0);
    vec3 worldPos = vec3(
        dot(boneMat[boneIdx], localPos),
        dot(boneMat[boneIdx + 1], localPos),
        dot(boneMat[boneIdx + 2], localPos)
    );
    vec3 worldNormal = normalize(vec3(
        dot(boneMat[boneIdx].xyz, vaNormal),
        dot(boneMat[boneIdx + 1].xyz, vaNormal),
        dot(boneMat[boneIdx + 2].xyz, vaNormal)
    ));

    float ndotl = max(dot(worldNormal, -dLightDir.xyz), 0.0);
    float light = clamp(lightInfo.y + ndotl * (1.0 - lightInfo.y), 0.25, 1.5);
    vColor = vec4(colorMix.rgb * light, lightInfo.x);
    vTexCoord = vaTexCoord * texOffset.zw + texOffset.xy;

#ifdef CSO_ENV
    vec3 viewDir = normalize(worldPos - worldEye.xyz);
    vReflect = reflect(viewDir, worldNormal);
#endif

    gl_Position = muWVP * vec4(worldPos, 1.0);
}
