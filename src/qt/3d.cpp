module;

#include <Qt3DCore/QEntity>
#include <Qt3DCore/QTransform>
#include <Qt3DExtras/QGoochMaterial>
#include <Qt3DExtras/QCylinderMesh>
#include <Qt3DCore/QEntity>
#include <QGeometry>
#include <QGeometryRenderer>
#include <QAttribute>
#include <QBuffer>
#include <Qt3DExtras/QPerVertexColorMaterial>
#include <Qt3DExtras/Qt3DWindow>
#include <Qt3DExtras/QOrbitCameraController>
#include <Qt3DExtras/QForwardRenderer>
#include <Qt3DRender/QCamera>

export module qt.q3d;

export namespace Qt3DCore
{
using ::Qt3DCore::QAttribute;
using ::Qt3DCore::QBuffer;
using ::Qt3DCore::QEntity;
using ::Qt3DCore::QGeometry;
using ::Qt3DCore::QTransform;
}

export namespace Qt3DRender
{
using ::Qt3DRender::QCamera;
using ::Qt3DRender::QGeometryRenderer;
}

export namespace Qt3DExtras
{
using ::Qt3DExtras::QCylinderMesh;
using ::Qt3DExtras::QGoochMaterial;
using ::Qt3DExtras::QPerVertexColorMaterial;
using ::Qt3DExtras::Qt3DWindow;
}
