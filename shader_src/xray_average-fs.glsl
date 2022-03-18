#version 450

out vec4 fragmentColor;
in vec2 texCoord;
uniform mat4 viewProjection;
uniform mat4 inversViewProjection;
uniform sampler3D volumeTexture;
uniform vec3 volumeDimensions;
uniform vec3 volumeSpacing;

float calcDepth(vec3 pos) {
    float far = 1.0;
    float near = -1.0;
    vec4 clip_space_pos = viewProjection * vec4(pos, 1.0);
    float ndc_depth = clip_space_pos.z / clip_space_pos.w;
    return (((far - near) * ndc_depth) + near + far) / 2.0;
}

bool inBounds(vec3 pos, vec3 normalizedVolSize) {
    vec3 s = normalizedVolSize;
    return
    pos.x >= -s.x &&
    pos.x <=  s.x &&
    pos.y >= -s.y &&
    pos.y <=  s.y &&
    pos.z >= -s.z &&
    pos.z <=  s.z;
}

// left: 0, right: 1, bottom: 2, top: 3, back: 4, front: 5
bool intersectBox(vec3 rayOrigin, vec3 rayDir, vec3 normalizedVolSize, out float nearestPositiveHit, out int hitSide) {
    vec3 topLeft = -normalizedVolSize;
    vec3 bottomRight = normalizedVolSize;
    if (
    topLeft.x > bottomRight.x ||
    topLeft.y > bottomRight.y ||
    topLeft.z > bottomRight.z
    ) {
        return false;
    }

    vec3 center = topLeft + (bottomRight - topLeft) / 2.0f;

    float tmin, tmax, tymin, tymax, tzmin, tzmax;

    int sideHitNear;
    int sideHitFar;

    if (rayDir.x >= 0) {
        tmin = (topLeft.x - rayOrigin.x) / rayDir.x;
        tmax = (bottomRight.x - rayOrigin.x) / rayDir.x;
        sideHitNear = 0;
        sideHitFar = 1;
    }
    else {
        tmin = (bottomRight.x - rayOrigin.x) / rayDir.x;
        tmax = (topLeft.x - rayOrigin.x) / rayDir.x;
        sideHitNear = 1;
        sideHitFar = 0;
    }
    if (rayDir.y >= 0) {
        tymin = (topLeft.y - rayOrigin.y) / rayDir.y;
        tymax = (bottomRight.y - rayOrigin.y) / rayDir.y;
    }
    else {
        tymin = (bottomRight.y - rayOrigin.y) / rayDir.y;
        tymax = (topLeft.y - rayOrigin.y) / rayDir.y;
    }

    if ( (tmin > tymax) || (tymin > tmax) ) {
        return false;
    }

    if (tymin > tmin) {
        if (rayDir.y >= 0) {
            sideHitNear = 2;
        } else {
            sideHitNear = 3;
        }
        tmin = tymin;
    }
    if (tymax < tmax) {
        if (rayDir.y >= 0) {
            sideHitFar = 2;
        } else {
            sideHitFar = 3;
        }
        tmax = tymax;
    }
    if (rayDir.z >= 0) {
        tzmin = (topLeft.z - rayOrigin.z) / rayDir.z;
        tzmax = (bottomRight.z - rayOrigin.z) / rayDir.z;
    }
    else {
        tzmin = (bottomRight.z - rayOrigin.z) / rayDir.z;
        tzmax = (topLeft.z - rayOrigin.z) / rayDir.z;
    }

    if ( (tmin > tzmax) || (tzmin > tmax) ) {
        return false;
    }
    if (tzmin > tmin) {
        if (rayDir.z >= 0) {
            sideHitNear = 4;
        } else {
            sideHitNear = 5;
        }
        tmin = tzmin;
    }
    if (tzmax < tmax) {
        if (rayDir.z >= 0) {
            sideHitFar = 4;
        } else {
            sideHitFar = 5;
        }
        tmax = tzmax;
    }

    if (tmin >= 0.0f && tmax >= 0.0f) {
        if (tmin < tmax) {
            nearestPositiveHit = tmin;
            hitSide = sideHitNear;
        } else {
            nearestPositiveHit = tmax;
            hitSide = sideHitFar;
        }
    } else if (tmin >= 0.0f) {
        nearestPositiveHit = tmin;
        hitSide = sideHitNear;
    } else if (tmax >= 0.0f) {
        nearestPositiveHit = tmax;
        hitSide = sideHitFar;
    } else {
        if (tmin > tmax) {
            nearestPositiveHit = tmin;
            hitSide = sideHitNear;
        } else {
            nearestPositiveHit = tmax;
            hitSide = sideHitFar;
        }
    }
    return true;
}

void main() {

    vec4 near_raw = inversViewProjection * vec4(texCoord, -1.0, 1.0);
    vec4 near = near_raw / near_raw.w;
    vec4 far_raw = inversViewProjection * vec4(texCoord, 1.0, 1.0);
    vec4 far = far_raw / far_raw.w;
    vec3 ray_origin = near.xyz;
    vec3 ray_direction = normalize((far-near).xyz);

    vec3 volSize = volumeSpacing * volumeDimensions;
    float m = max(max(volSize.x, volSize.y), volSize.z);
    vec3 normalizedVolSize = volSize / m;
    float nearestPositiveHit = 0.0;
    int hitSide = 0;
    if (!intersectBox(ray_origin, ray_direction, normalizedVolSize, nearestPositiveHit, hitSide)) {
        discard;
    }

    vec3 hit_pos = ray_origin + nearestPositiveHit * ray_direction;


    vec3 step_direction = ray_direction / m;
    float value = 0.0;

    vec3 ray_pos = hit_pos;
    uint sample_count = 0u;

    do {
        value += texture(volumeTexture, clamp((ray_pos / normalizedVolSize / 2.0)+0.5, 0.0, 1.0)).r;
        ray_pos += step_direction;
        sample_count++;
    } while(inBounds(ray_pos, normalizedVolSize));

    fragmentColor = vec4(vec3(value/float(sample_count)), 1.0);
    gl_FragDepth = calcDepth(hit_pos);
}
