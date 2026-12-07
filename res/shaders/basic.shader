#shader vertex
#version 330 core

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 tex_coord;
layout(location = 2) in float a_texture_id;

out vec2 v_tex_coord;
out float v_texture_id;

uniform mat4 u_mvp;

void main()
{
    gl_Position = u_mvp * position;
    v_tex_coord = tex_coord;
    v_texture_id = a_texture_id;
}



#shader fragment
#version 330 core

layout(location = 0) out vec4 color;

in vec2 v_tex_coord;
in float v_texture_id;

uniform sampler2D u_textures[16];

void main()
{
    vec4 tex_color;
    int index = int(v_texture_id);
    
    switch (index) {
        case 0:
            tex_color = texture(u_textures[0], v_tex_coord);
            break;

        case 1:
            tex_color = texture(u_textures[1], v_tex_coord);
            break;

        case 2:
            tex_color = texture(u_textures[2], v_tex_coord);
            break;

        case 3:
            tex_color = texture(u_textures[3], v_tex_coord);
            break;

        case 4:
            tex_color = texture(u_textures[4], v_tex_coord);
            break;

        case 5:
            tex_color = texture(u_textures[5], v_tex_coord);
            break;

        case 6:
            tex_color = texture(u_textures[6], v_tex_coord);
            break;

        default:
            tex_color = vec4(1.0, 0.0, 1.0, 1.0);
            break;
    }
    color = tex_color;
}