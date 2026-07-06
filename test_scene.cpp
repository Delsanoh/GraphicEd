#include <QtTest>
#include <QBuffer>
#include <QDataStream>
#include <QDebug>
#include "core/Scene.h"
#include "core/Shapes.h"

class TestScene : public QObject
{
    Q_OBJECT

private slots:
    void testAddShape();
    void testRemoveShape();
    void testSelection();
    void testFindShape();
    void testMoveShape();
    void testSerialization();
    void testBoundingRect();
    void testShapeContains();
    void testUndoRedo();
    void testCopyPaste();
};

void TestScene::testAddShape()
{
    qDebug() << "[TEST] addShape";

    Scene scene;
    qDebug() << "  Количество фигур до: 0";
    QCOMPARE(scene.shapeCount(), 0);

    auto* rect = new RectangleShape(QPointF(0, 0), QPointF(100, 80));
    scene.addShape(rect);

    qDebug() << "  Количество фигур после: 1";
    QCOMPARE(scene.shapeCount(), 1);
    QVERIFY(scene.shapeAt(0) == rect);

    qDebug() << "  ✅ PASSED\n";
}

void TestScene::testRemoveShape()
{
    qDebug() << "[TEST] removeShape";

    Scene scene;
    auto* rect = new RectangleShape(QPointF(0, 0), QPointF(100, 80));
    scene.addShape(rect);

    qDebug() << "  Количество фигур до удаления: 1";
    QCOMPARE(scene.shapeCount(), 1);

    scene.removeShape(0);

    qDebug() << "  Количество фигур после удаления: 0";
    QCOMPARE(scene.shapeCount(), 0);

    qDebug() << "  ✅ PASSED\n";
}

void TestScene::testSelection()
{
    qDebug() << "[TEST] selection";

    Scene scene;
    auto* rect = new RectangleShape(QPointF(0, 0), QPointF(100, 80));
    scene.addShape(rect);

    scene.selectShape(0);
    qDebug() << "  Фигура выделена: " << (scene.selectedShape() == rect);
    QVERIFY(scene.selectedShape() == rect);
    QVERIFY(rect->isSelected());

    scene.clearSelection();
    qDebug() << "  Выделение снято: " << (scene.selectedShape() == nullptr);
    QVERIFY(scene.selectedShape() == nullptr);
    QVERIFY(!rect->isSelected());

    qDebug() << "  ✅ PASSED\n";
}

void TestScene::testFindShape()
{
    qDebug() << "[TEST] findShape";

    Scene scene;
    auto* rect = new RectangleShape(QPointF(0, 0), QPointF(100, 80));
    scene.addShape(rect);

    Shape* found = scene.findShapeAt(QPointF(50, 40));
    qDebug() << "  Поиск в центре (50,40): " << (found == rect);
    QVERIFY(found == rect);

    found = scene.findShapeAt(QPointF(200, 200));
    qDebug() << "  Поиск вне области (200,200): " << (found == nullptr);
    QVERIFY(found == nullptr);

    qDebug() << "  ✅ PASSED\n";
}

void TestScene::testMoveShape()
{
    qDebug() << "[TEST] moveShape";

    Scene scene;
    auto* rect = new RectangleShape(QPointF(0, 0), QPointF(100, 80));
    scene.addShape(rect);
    scene.selectShape(0);

    QRectF oldRect = rect->boundingRect();
    QPointF oldCenter = oldRect.center();
    qDebug() << "  Старый центр: (" << oldCenter.x() << ", " << oldCenter.y() << ")";

    scene.moveSelected(QPointF(50, 30));

    QRectF newRect = rect->boundingRect();
    QPointF newCenter = newRect.center();
    qDebug() << "  Новый центр: (" << newCenter.x() << ", " << newCenter.y() << ")";

    QCOMPARE(newCenter - oldCenter, QPointF(50, 30));
    qDebug() << "  ✅ PASSED\n";
}

void TestScene::testSerialization()
{
    qDebug() << "[TEST] serialization";

    Scene scene;

    auto* rect = new RectangleShape(QPointF(0, 0), QPointF(100, 80));
    rect->setStrokeColor(Qt::blue);
    rect->setFillColor(Qt::yellow);
    rect->setStrokeWidth(3);
    scene.addShape(rect);

    auto* circle = new CircleShape(QPointF(50, 50), 30);
    circle->setStrokeColor(Qt::red);
    scene.addShape(circle);

    qDebug() << "  Фигур до сохранения: 2";

    QByteArray data;
    QBuffer buffer(&data);
    buffer.open(QIODevice::WriteOnly);
    QDataStream out(&buffer);
    out.setVersion(QDataStream::Qt_6_0);

    QVERIFY(scene.save(out));
    buffer.close();
    QVERIFY(data.size() > 0);

    qDebug() << "  Размер данных: " << data.size() << " байт";

    QBuffer inBuffer(&data);
    inBuffer.open(QIODevice::ReadOnly);
    QDataStream in(&inBuffer);
    in.setVersion(QDataStream::Qt_6_0);

    Scene newScene;
    QVERIFY(newScene.load(in));

    qDebug() << "  Фигур после загрузки: " << newScene.shapeCount();
    QCOMPARE(newScene.shapeCount(), 2);

    Shape* loadedRect = newScene.shapeAt(0);
    QCOMPARE(loadedRect->type(), ShapeType::Rectangle);
    QCOMPARE(loadedRect->strokeColor(), QColor(Qt::blue));
    QCOMPARE(loadedRect->fillColor(), QColor(Qt::yellow));
    QCOMPARE(loadedRect->strokeWidth(), 3);
    qDebug() << "  Прямоугольник: OK";

    Shape* loadedCircle = newScene.shapeAt(1);
    QCOMPARE(loadedCircle->type(), ShapeType::Circle);
    QCOMPARE(loadedCircle->strokeColor(), QColor(Qt::red));
    qDebug() << "  Окружность: OK";

    qDebug() << "  ✅ PASSED\n";
}

void TestScene::testBoundingRect()
{
    qDebug() << "[TEST] boundingRect";

    auto* rect = new RectangleShape(QPointF(0, 0), QPointF(100, 80));
    QRectF bounds = rect->boundingRect();
    qDebug() << "  Прямоугольник: ширина=" << bounds.width() << " высота=" << bounds.height();
    QVERIFY(bounds.width() >= 100);
    QVERIFY(bounds.height() >= 80);

    auto* circle = new CircleShape(QPointF(50, 50), 30);
    bounds = circle->boundingRect();
    qDebug() << "  Окружность: ширина=" << bounds.width() << " высота=" << bounds.height();
    QVERIFY(bounds.width() >= 60);
    QVERIFY(bounds.height() >= 60);

    qDebug() << "  ✅ PASSED\n";
}

void TestScene::testShapeContains()
{
    qDebug() << "[TEST] shapeContains";

    auto* rect = new RectangleShape(QPointF(0, 0), QPointF(100, 80));
    QVERIFY(rect->contains(QPointF(50, 40)));
    qDebug() << "  (50,40) в прямоугольнике: TRUE";

    QVERIFY(!rect->contains(QPointF(150, 40)));
    qDebug() << "  (150,40) в прямоугольнике: FALSE";

    auto* circle = new CircleShape(QPointF(50, 50), 30);
    QVERIFY(circle->contains(QPointF(50, 50)));
    qDebug() << "  (50,50) в окружности: TRUE";

    QVERIFY(circle->contains(QPointF(70, 50)));
    qDebug() << "  (70,50) в окружности: TRUE";

    QVERIFY(!circle->contains(QPointF(90, 50)));
    qDebug() << "  (90,50) в окружности: FALSE";

    qDebug() << "  ✅ PASSED\n";
}

void TestScene::testUndoRedo()
{
    qDebug() << "[TEST] undoRedo";

    Scene scene;
    auto* rect = new RectangleShape(QPointF(0, 0), QPointF(100, 80));
    scene.addShape(rect);

    qDebug() << "  Фигур после добавления: 1";
    QCOMPARE(scene.shapeCount(), 1);
    QVERIFY(scene.canUndo());
    QVERIFY(!scene.canRedo());

    scene.undo();
    qDebug() << "  Фигур после Undo: 0";
    QCOMPARE(scene.shapeCount(), 0);
    QVERIFY(scene.canRedo());

    scene.redo();
    qDebug() << "  Фигур после Redo: 1";
    QCOMPARE(scene.shapeCount(), 1);

    qDebug() << "  ✅ PASSED\n";
}

void TestScene::testCopyPaste()
{
    qDebug() << "[TEST] copyPaste";

    Scene scene;
    auto* rect = new RectangleShape(QPointF(0, 0), QPointF(100, 80));
    rect->setStrokeColor(Qt::blue);
    scene.addShape(rect);
    scene.selectShape(0);

    scene.copySelected();
    qDebug() << "  Буфер обмена: " << (scene.hasClipboard() ? "есть" : "пуст");
    QVERIFY(scene.hasClipboard());

    scene.paste();
    qDebug() << "  Фигур после вставки: 2";
    QCOMPARE(scene.shapeCount(), 2);

    Shape* copied = scene.shapeAt(1);
    QVERIFY(copied != rect);
    QCOMPARE(copied->type(), ShapeType::Rectangle);
    QCOMPARE(copied->strokeColor(), QColor(Qt::blue));
    qDebug() << "  Вставленная фигура: OK";

    qDebug() << "  ✅ PASSED\n";
}

QTEST_MAIN(TestScene)
#include "test_scene.moc"