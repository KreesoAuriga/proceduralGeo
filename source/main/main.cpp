#include "common.h"
#include "PhysicsObject.h"
#include "RenderableObject.h"
#include "SystemWindow.h"

int main()
{
    try
    {

        SystemWindow system_window{};

        const VertexShader vertexShader{Resource_Directory "shaders/Vertex.shader", 50};
        const FragmentShader fragmentShader{Resource_Directory "shaders/Fragment.shader", 50};

        Material cube_material{};
        cube_material.setColor(glm::vec3{0.0f, 0.0f, 1.0f});
        cube_material.setLightingWeights(0.0f, 0.8f, 0.2f, 4.0f);

        Material background_material{};
        background_material.setLightingWeights(0.1f, 0.4f, 1.0f, 256.0f);

        PhysicsObject cube;
        std::vector<GLfloat> vertices;
        std::vector<GLuint> indices;
        cube.initializeProceduralObject(RenderableObject::PolyhedronType::DODECAHEDRON, 50.0f, vertices, indices, vertexShader, fragmentShader, cube_material);

        cube.initializePhysics(1.0f, 1.0f);
        cube.scale(glm::vec3{1.0f, 1.0f, 1.0f});
        cube.translate(glm::vec3{static_cast<float>(g_window_width_px) / 2.0f, static_cast<float>(g_window_height_px) / 2.0f, -g_screen_depth / 2.0f});

        PhysicsObject background;
        background.initializeObject(Resource_Directory "objects/Background.object", vertexShader, fragmentShader, background_material);
        background.initializePhysics(0.0f, 0.9f, 0.5f, false, true);
        background.scale(glm::vec3{static_cast<float>(g_window_width_px), static_cast<float>(g_window_height_px), g_screen_depth});
        background.translate(glm::vec3{static_cast<float>(g_window_width_px) / 2.0f, -static_cast<float>(g_window_height_px) / 2.0f, -g_screen_depth / 2.0f});

        unsigned int frames_per_render{100};
        unsigned int frame_num{0};
        float start_time{g_current_time_seconds};
        float end_time{0};
        float fps{300.0f};

        GLCall(glEnable(GL_DEPTH_TEST)) while (system_window.isOpen())
        {
            GLCall(glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);)

                g_delta_time = 1.0f / fps;
            PhysicsObject::updateAllPhysics();

            cube.draw();
            background.draw();

            system_window.update();

            if (++frame_num == frames_per_render) [[unlikely]]
            {
                end_time = g_current_time_seconds;
                fps = frames_per_render / (end_time - start_time);
                std::cerr << '\r' << fps;
                frame_num = 0;
                start_time = g_current_time_seconds;
            }
        }
        return 0;
    }
    catch (const std::exception &e)
    {
        std::cout << "Exception caught: " << e.what() << std::endl;
        std::cin.get(); // Keep window open
        return -1;
    }
}