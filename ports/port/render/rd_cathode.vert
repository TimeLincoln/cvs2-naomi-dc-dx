#version 450
/* rd_cathode.vert: one triangle over the whole target, for each of Cathode's passes (rd_cathode.c) */
void main()
{
    vec2 k = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2);
    gl_Position = vec4(k * 2.0 - 1.0, 0.0, 1.0);
}
