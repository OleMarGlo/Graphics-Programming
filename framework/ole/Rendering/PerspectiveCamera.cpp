#include "PerspectiveCamera.h"
#include <glm/gtc/matrix_transform.hpp>

PerspectiveCamera::PerspectiveCamera(
    const Frustrum& frustrum,
    const glm::vec3& position,
    const glm::vec3& lookAt,
    const glm::vec3& upVector)
    : Camera(), LookAt(lookAt), UpVector(upVector), CameraFrustrum(frustrum)
{
    this->Position = position;
    this->RecalculateMatrix();
}

void PerspectiveCamera::RecalculateMatrix()
{
    // Calculate the perspective projection matrix
    this->ProjectionMatrix = glm::perspective(
        glm::radians(this->CameraFrustrum.angle),
        this->CameraFrustrum.width / this->CameraFrustrum.height,
        this->CameraFrustrum.near,
        this->CameraFrustrum.far);

    // Calculate the view matrix using LookAt and UpVector
    this->ViewMatrix = glm::lookAt(this->Position, this->LookAt, this->UpVector);

    this->ViewProjectionMatrix = this->ProjectionMatrix * this->ViewMatrix;
}