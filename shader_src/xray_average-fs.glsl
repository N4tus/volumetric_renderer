#version 450

out vec4 fragmentColor;
in vec2 texCoord;
uniform mat4 viewProjection;
uniform mat4 inversViewProjection;
uniform sampler3D volumeTexture;
uniform vec3 volumeDimensions;
uniform vec3 volumeSpacing;

uniform sampler2D skipWhitespaceStart;
uniform sampler2D skipWhitespaceEnd;
uniform sampler1D transferFunction;

float calcDepth(vec3 pos) {
    float far = 1.0;
    float near = -1.0;
    vec4 clip_space_pos = viewProjection * vec4(pos, 1.0);
    float ndc_depth = clip_space_pos.z / clip_space_pos.w;
    return (((far - near) * ndc_depth) + near + far) / 2.0;
}

void main() {

    float whitespaceStart = texture(skipWhitespaceStart, texCoord*0.5 + 0.5).r;
    float whitespaceEnd = texture(skipWhitespaceEnd, texCoord*0.5 + 0.5).r;
    if (whitespaceStart - whitespaceEnd > 0.0) {
        discard;
    }

    whitespaceStart = whitespaceStart*2.0-1.0;
    whitespaceEnd = whitespaceEnd*2.0-1.0;

    vec3 volSize = volumeSpacing * volumeDimensions;
    float m = max(max(volSize.x, volSize.y), volSize.z);
    vec3 normalizedVolSize = volSize / m;

    vec4 whitespaceStartPos_raw = inversViewProjection * vec4(texCoord, whitespaceStart, 1.0);
    vec3 whitespaceStartPos = whitespaceStartPos_raw.xyz / whitespaceStartPos_raw.w;
    vec4 whitespaceEndPos_raw = inversViewProjection * vec4(texCoord, whitespaceEnd, 1.0);
    vec3 whitespaceEndPos = whitespaceEndPos_raw.xyz / whitespaceEndPos_raw.w;

    vec3 ray_direction = normalize(whitespaceEndPos-whitespaceStartPos);
    vec3 step_direction = ray_direction / m;
    float value = 0.0;

    vec3 ray_pos = whitespaceStartPos;

    float nonWhitespacedistance = distance(whitespaceStartPos, whitespaceEndPos);

    uint sample_count = 0u;

    do {
        float rawValue = texture(volumeTexture, clamp((ray_pos / normalizedVolSize / 2.0)+0.5, 0.0, 1.0)).r;
        float v = texture(transferFunction, rawValue).a;
        if (v > 0.02) {
            value += v;
            sample_count++;
        }
        ray_pos += step_direction;
    } while(nonWhitespacedistance > distance(whitespaceStartPos, ray_pos));

    fragmentColor = vec4(vec3(value/float(sample_count)), 1.0);
    gl_FragDepth = calcDepth(whitespaceStartPos);
}
