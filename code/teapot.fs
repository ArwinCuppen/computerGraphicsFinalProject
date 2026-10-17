#version 130
 
// Output color
out vec4 fragcolor;

uniform bool toonshader;
uniform bool diffuseshader; 
uniform vec3 light_position;
uniform vec3 light_intensity;

// Variables from vertex to fragment shader
in vec3 _normal; //normal vector
in vec4 _position; //position vector


void main()
{
    if (toonshader) {
        vec3 normaal = normalize(_normal);
        vec3 licht = normalize( -light_position);

        float angle = max(dot(normaal, licht), 0.0);
        float steps = 4.0;
        float toonStep = ceil(angle * steps) / steps;

        toonStep = max(toonStep, 0.2);

        vec3 baseColor = vec3(0.0, 1.0, 1.0);
        vec3 finalLight = light_intensity * toonStep;
        vec3 result = clamp(baseColor * finalLight, 0.0, 1.0);
        fragcolor = vec4(result, 1.0);
        

    } else if(diffuseshader) {
        vec3 normaal = normalize(_normal);
        vec3 licht = normalize( -light_position);
        float angle = max(dot(normaal, licht), 0.0);
        float diffuseIntensity = angle + 0.2;
        float brightness = length(light_intensity);
        vec3 baseColor = vec3(0.0, 1.0, 0.0);

        vec3 result = clamp(baseColor * brightness * diffuseIntensity, 0.0, 1.0);
        fragcolor = vec4(result, 1.0);

        
    } else {
        //original 
        //simplified lighting model 
        vec3 light = vec3(0.6, 0.0, 0.0);
        float intensity = _normal.x*0.5 + (1 - _normal.z)*0.5;
        if (intensity < 0.0) intensity = 0.0;
        intensity = intensity + 0.01; // ambient lighting
        light = clamp(light * intensity, 0.0, 1.0);
        fragcolor = vec4(light, 1.0);

    }
}
