// shadow.fs
#version 130

out vec4 fragcolor;

// sla diepte waarde op in rgb kanalen 
void main()
{
    float d = clamp(gl_FragCoord.z, 0.0, 0.99999);
    vec3 enc = fract(vec3(1.0, 255.0, 65025.0) * d);
    enc -= enc.yzz * vec3(1.0 / 255.0, 1.0 / 255.0, 0.0);
    fragcolor = vec4(enc, 1.0);
}