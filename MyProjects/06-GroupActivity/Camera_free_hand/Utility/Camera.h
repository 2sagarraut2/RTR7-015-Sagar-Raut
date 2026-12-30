#ifndef CAMERA_H
#define CAMERA_H

#include "..\Common.h"

typedef struct Camera
{
    // use directly by gluLookAt()
    GLfloat eye[3];
    GLfloat target[3];
    GLfloat upVector[3];

    // camera basics foundational to camera

    GLfloat front[3];
    GLfloat right[3];

    // Orientation in degree
    GLfloat pitch; // rotation around x axis
    GLfloat yaw;   // rotation around y axis

    // movements flag
    GLfloat xMove;
    GLfloat yMove;
    GLfloat zMove;

    // camera speed
    GLfloat cameraSpeed;

    // return to reset
    GLfloat homeEye[3];
    GLfloat homePitch;
    GLfloat homeyaw;

} Camera;

// camera normalization
static void cam_normalize(float v[3])
{
    GLfloat len = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if (len > 0.0f)
    {
        v[0] = v[0] / len;
        v[1] = v[1] / len;
        v[2] = v[2] / len;
    }
}

// cameras cross product
static void cam_cross(const float a[3], const float b[3], float out[3])
{
    out[0] = (a[1] * b[2]) - (a[2] * b[1]);
    out[1] = (a[2] * b[0]) - (a[0] * b[2]);
    out[2] = (a[0] * b[1]) - (a[1] * b[0]);
}

// camera update vector
static void cameraUpdateVectors(Camera *cam)
{
    const float DEGTORAD = 3.1415926535897 / 180.0f;
    float pitchRad = cam->pitch * DEGTORAD;

    float yawRad = cam->yaw * DEGTORAD;

    float worlup[3] = {0.0f, 1.0f, 0.0f};

    // front
    cam->front[0] = cosf(pitchRad) * sinf(yawRad);
    cam->front[1] = sinf(pitchRad);
    cam->front[2] = cosf(pitchRad) * cosf(yawRad);

    // front vector normalize
    cam_normalize(cam->front);

    // right and up
    cam_cross(cam->front, worlup, cam->right);
    cam_normalize(cam->right);

    cam_cross(cam->right, cam->front, cam->upVector);
    cam_normalize(cam->upVector);
}

// update camera
static void updateCamers(Camera *cam)
{
    cameraUpdateVectors(cam);

    // move cameras along axis
    for (int i = 0; i < 3; i++)
    {
        cam->eye[i] = cam->eye[i] + cam->front[i] * (cam->zMove * cam->cameraSpeed);
        cam->eye[i] = cam->eye[i] + cam->right[i] * (cam->xMove * cam->cameraSpeed);
        cam->eye[i] = cam->eye[i] + cam->upVector[i] * (cam->yMove * cam->cameraSpeed);
    }

    // target for gluLookat()
    for (int i = 0; i < 3; i++)
    {
        cam->target[i] = cam->eye[i] + cam->front[i];
    }
}

// reset camera movement
static void resetCamersMovement(Camera *cam)
{
    cam->xMove = 0.0f;
    cam->yMove = 0.0f;
    cam->zMove = 0.0f;
}

// reset camera
static void resetCamers(Camera *cam)
{
    cam->eye[0] = cam->homeEye[0];
    cam->eye[1] = cam->homeEye[1];
    cam->eye[2] = cam->homeEye[2];

    cam->pitch = cam->homePitch;
    cam->yaw = cam->homeyaw;

    resetCamersMovement(cam);
    cameraUpdateVectors(cam);
}

// initialize camera
static void initCamera(Camera *cam, float posX, float posY, float posZ, float pitch, float yaw)
{
    cam->eye[0] = posX;
    cam->eye[1] = posY;
    cam->eye[2] = posZ;

    cam->pitch = pitch;
    cam->yaw = yaw;

    cam->homeEye[0] = posX;
    cam->homeEye[1] = posY;
    cam->homeEye[2] = posZ;

    cam->homePitch = pitch;
    cam->homeyaw = yaw;

    cam->cameraSpeed = 0.015f;

    resetCamersMovement(cam);
    cameraUpdateVectors(cam);
}

static void recordCamersPos(const Camera *cam)
{
    if (SR_gpSplineData != NULL)
    {
        fprintf(SR_gpSplineData, "\neyeX: %f eyeY: %f eyeZ: %f\n", cam->eye[0], cam->eye[1], cam->eye[2]);
        fprintf(SR_gpSplineData, "\nPitch: %f yaw: %f\n", cam->pitch, cam->yaw);
        fflush(SR_gpSplineData);
    }
}

#endif
