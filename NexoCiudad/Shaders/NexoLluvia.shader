// Documentacion de uso en Unreal Engine 5
// 1. Crear material M_LluviaPantalla (dominio Post Process o Translucent).
// 2. Anadir Custom Node e incluir /Project/Shaders/NexoLluvia.ush
// 3. Codigo del Custom Node:
//    return NexoLluvia(UV, Time, Densidad, Velocidad, Viento);
// 4. Conectar a Emissive y Opacity.
// 5. El director de clima C++ ya genera lluvia volumetrica por instancias;
//    este shader es la capa cinematografica de camara/superficie.
