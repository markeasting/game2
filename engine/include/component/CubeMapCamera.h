#pragma once

#include "common/gl.h"
#include "common/glm.h"

#include "component/Camera.h"
#include "component/Component.h"
#include "gameobject/GameObject.h"
#include "gfx/CubeMapTexture.h"
#include "gfx/FrameBuffer.h"
#include <cstdio>
#include <iostream>
#include <glm/gtx/string_cast.hpp> // Required for glm::to_string

class CubeMapCamera : public Camera {
public:

    CubeMapTexture m_cubemapTexture;

    CubeMapCamera() : Camera({
        .isCubemap = true,
        .fov = 90.0f,          // Cubemap = 90 degree FOV
        .nearPlane = 0.01f,    // Near clipping plane
        .farPlane = 20.0f      // Far clipping plane
    }) {
        m_frameBuffer = FrameBuffer({
            .useHdr = false,
            .attachDefaultColorAttachment = false,  // Don't attach default color attachment
            .attachRenderBufferObject = true        // Add RBO to handle depth
        });

        m_frameBuffer.addCubemapAttachment(
            GL_COLOR_ATTACHMENT0
        );

        m_frameBuffer.setSize(CUBE_MAP_SIZE, CUBE_MAP_SIZE);

        CHECK_GL_ERROR_THROW();

        // Set the projection matrix for cubemap rendering
        m_projectionMatrix = glm::perspective(
            glm::radians(m_settings.fov), 
            1.0f, // Aspect ratio is 1:1 for cubemaps
            m_settings.nearPlane, 
            m_settings.farPlane
        );

        CHECK_GL_ERROR_THROW();

        m_cubemapTexture.loadCubemap({
            "textures/skybox/right.jpg",
            "textures/skybox/left.jpg",
            "textures/skybox/top.jpg",
            "textures/skybox/bottom.jpg",
            "textures/skybox/front.jpg",
            "textures/skybox/back.jpg"
        });
    };

    ~CubeMapCamera() override = default;

    virtual void setSize(
        const int frameBufferWidth, 
        const int frameBufferHeight
    ) override {
        printf("CubeMapCamera::setSize(%d, %d)\n", CUBE_MAP_SIZE, CUBE_MAP_SIZE);
        m_frameBuffer.setSize(CUBE_MAP_SIZE, CUBE_MAP_SIZE);
    };

    void update(float time, float dt) override {
        m_viewMatrix = glm::lookAt(
            gameObject->m_transform->getPosition(),
            gameObject->m_transform->getPosition() + directions[faceIndex],
            ups[faceIndex]
        );
        m_viewProjectionMatrix = m_projectionMatrix * m_viewMatrix;
    };

    void nextFace() {
        if (faceIndex >= 6) {
            faceIndex = 0;
        }

        m_viewMatrix = glm::lookAt(
            gameObject->m_transform->getPosition(),
            gameObject->m_transform->getPosition() + directions[faceIndex],
            ups[faceIndex]
        );
        m_viewProjectionMatrix = m_projectionMatrix * m_viewMatrix;

        // std::cout << glm::to_string(m_viewMatrix) << std::endl;
        // std::cout << glm::to_string(m_viewProjectionMatrix) << std::endl;

        m_frameBuffer.bind();
        glFramebufferTexture2D(
            GL_FRAMEBUFFER,
            GL_COLOR_ATTACHMENT0,
            GL_TEXTURE_CUBE_MAP_POSITIVE_X + faceIndex,
            m_frameBuffer.getAttachment(GL_COLOR_ATTACHMENT0).texture,
            0
        );

        CHECK_GL_ERROR_THROW();

        faceIndex++;
    }

    int getTexture() {
        // return m_frameBuffer.getAttachment(GL_COLOR_ATTACHMENT0).texture;
        return m_cubemapTexture.getId();
    }

protected: 
    const int CUBE_MAP_SIZE = 128;

    int faceIndex = 0;

    glm::vec3 directions[6] = {
        glm::vec3(1, 0, 0),  // +X
        glm::vec3(-1, 0, 0), // -X
        glm::vec3(0, 1, 0),  // +Y
        glm::vec3(0, -1, 0), // -Y
        glm::vec3(0, 0, 1),  // +Z
        glm::vec3(0, 0, -1)  // -Z
    };

    glm::vec3 ups[6] = {
        glm::vec3(0, 1, 0),  // +X
        glm::vec3(0, 1, 0),  // -X
        glm::vec3(0, 0, -1), // +Y
        glm::vec3(0, 0, 1),  // -Y
        glm::vec3(0, 1, 0),  // +Z
        glm::vec3(0, 1, 0)   // -Z
    };
};
