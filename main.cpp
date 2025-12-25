#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <string>
#include <sstream>

using namespace std;

const double MATH_PI = 3.14159265358979323846;
const double COMPARISON_EPSILON = 1e-6;

// Структура для представления геометрической точки
struct GeometryPoint {
    double coordinateX, coordinateY;

    GeometryPoint(double x = 0.0, double y = 0.0) : coordinateX(x), coordinateY(y) {}
};

// Вычисление евклидова расстояния между двумя точками
double calculatePointDistance(const GeometryPoint& first, const GeometryPoint& second) {
    double deltaX = second.coordinateX - first.coordinateX;
    double deltaY = second.coordinateY - first.coordinateY;
    return sqrt(deltaX * deltaX + deltaY * deltaY);
}

// Вычисление площади многоугольника методом шнуровки
double calculatePolygonSurfaceArea(const vector<GeometryPoint>& polygonVertices) {
    double totalArea = 0.0;
    int vertexCount = polygonVertices.size();

    for (int currentIndex = 0; currentIndex < vertexCount; currentIndex++) {
        int nextIndex = (currentIndex + 1) % vertexCount;
        totalArea += polygonVertices[currentIndex].coordinateX * polygonVertices[nextIndex].coordinateY;
        totalArea -= polygonVertices[nextIndex].coordinateX * polygonVertices[currentIndex].coordinateY;
    }

    return fabs(totalArea) / 2.0;
}

// Вычисление длины контура многоугольника
double calculatePolygonBoundaryLength(const vector<GeometryPoint>& polygonVertices) {
    double totalLength = 0.0;
    int vertexCount = polygonVertices.size();

    for (int currentIndex = 0; currentIndex < vertexCount; currentIndex++) {
        int nextIndex = (currentIndex + 1) % vertexCount;
        totalLength += calculatePointDistance(polygonVertices[currentIndex], polygonVertices[nextIndex]);
    }

    return totalLength;
}

// Проверка, образуют ли три стороны прямоугольный треугольник
bool checkIfRightAngledTriangle(double sideA, double sideB, double sideC) {
    // Упорядочиваем стороны по возрастанию
    double triangleSides[3] = { sideA, sideB, sideC };
    sort(triangleSides, triangleSides + 3);

    // Применяем теорему Пифагора с учетом погрешности
    return fabs(triangleSides[2] * triangleSides[2] -
                (triangleSides[0] * triangleSides[0] + triangleSides[1] * triangleSides[1])) < COMPARISON_EPSILON;
}

// Классификация треугольника по сторонам
string classifyTriangleBySides(double sideA, double sideB, double sideC) {
    // Проверяем равносторонний треугольник
    if (fabs(sideA - sideB) < COMPARISON_EPSILON && fabs(sideB - sideC) < COMPARISON_EPSILON) {
        return "равносторонний";
    }
    // Проверяем равнобедренный треугольник
    else if (fabs(sideA - sideB) < COMPARISON_EPSILON ||
             fabs(sideB - sideC) < COMPARISON_EPSILON ||
             fabs(sideA - sideC) < COMPARISON_EPSILON) {

        if (checkIfRightAngledTriangle(sideA, sideB, sideC)) {
            return "равнобедренный прямоугольный";
        }
        return "равнобедренный";
    }
    // Проверяем прямоугольный треугольник
    else if (checkIfRightAngledTriangle(sideA, sideB, sideC)) {
        return "прямоугольный";
    }
    // Остальные случаи
    else {
        return "разносторонний";
    }
}

// Проверка параллельности двух отрезков
bool checkParallelSegments(const GeometryPoint& seg1Start, const GeometryPoint& seg1End,
                           const GeometryPoint& seg2Start, const GeometryPoint& seg2End) {
    double vec1X = seg1End.coordinateX - seg1Start.coordinateX;
    double vec1Y = seg1End.coordinateY - seg1Start.coordinateY;
    double vec2X = seg2End.coordinateX - seg2Start.coordinateX;
    double vec2Y = seg2End.coordinateY - seg2Start.coordinateY;

    // Проверяем коллинеарность через векторное произведение
    return fabs(vec1X * vec2Y - vec2X * vec1Y) < COMPARISON_EPSILON;
}

// Проверка перпендикулярности двух отрезков
bool checkPerpendicularSegments(const GeometryPoint& seg1Start, const GeometryPoint& seg1End,
                                const GeometryPoint& seg2Start, const GeometryPoint& seg2End) {
    double vec1X = seg1End.coordinateX - seg1Start.coordinateX;
    double vec1Y = seg1End.coordinateY - seg1Start.coordinateY;
    double vec2X = seg2End.coordinateX - seg2Start.coordinateX;
    double vec2Y = seg2End.coordinateY - seg2Start.coordinateY;

    // Проверяем через скалярное произведение
    return fabs(vec1X * vec2X + vec1Y * vec2Y) < COMPARISON_EPSILON;
}

// Определение типа четырехугольника
string identifyQuadrilateralType(const vector<GeometryPoint>& quadrilateralVertices) {
    if (quadrilateralVertices.size() != 4) return "не четырехугольник";

    // Вычисляем длины всех сторон
    double sideLengths[4];
    for (int sideIndex = 0; sideIndex < 4; sideIndex++) {
        int nextIndex = (sideIndex + 1) % 4;
        sideLengths[sideIndex] = calculatePointDistance(
            quadrilateralVertices[sideIndex],
            quadrilateralVertices[nextIndex]
            );
    }

    // Вычисляем длины диагоналей
    double diagonalAC = calculatePointDistance(quadrilateralVertices[0], quadrilateralVertices[2]);
    double diagonalBD = calculatePointDistance(quadrilateralVertices[1], quadrilateralVertices[3]);

    // Проверяем параллельность противоположных сторон
    bool oppositeSidesParallel1 = checkParallelSegments(
        quadrilateralVertices[0], quadrilateralVertices[1],
        quadrilateralVertices[2], quadrilateralVertices[3]
        );

    bool oppositeSidesParallel2 = checkParallelSegments(
        quadrilateralVertices[1], quadrilateralVertices[2],
        quadrilateralVertices[3], quadrilateralVertices[0]
        );

    // Проверяем перпендикулярность смежных сторон
    bool adjacentSidesPerpendicular[4];
    for (int cornerIndex = 0; cornerIndex < 4; cornerIndex++) {
        int prevIndex = (cornerIndex + 3) % 4;
        int nextIndex = (cornerIndex + 1) % 4;

        adjacentSidesPerpendicular[cornerIndex] = checkPerpendicularSegments(
            quadrilateralVertices[prevIndex], quadrilateralVertices[cornerIndex],
            quadrilateralVertices[cornerIndex], quadrilateralVertices[nextIndex]
            );
    }

    // Проверяем равенство всех сторон
    bool allSidesIdentical =
        fabs(sideLengths[0] - sideLengths[1]) < COMPARISON_EPSILON &&
        fabs(sideLengths[1] - sideLengths[2]) < COMPARISON_EPSILON &&
        fabs(sideLengths[2] - sideLengths[3]) < COMPARISON_EPSILON;

    // Проверяем равенство противоположных сторон
    bool oppositeSidesIdentical =
        fabs(sideLengths[0] - sideLengths[2]) < COMPARISON_EPSILON &&
        fabs(sideLengths[1] - sideLengths[3]) < COMPARISON_EPSILON;

    // Проверяем равенство диагоналей
    bool diagonalsIdentical = fabs(diagonalAC - diagonalBD) < COMPARISON_EPSILON;

    // Классификация четырехугольников
    if (allSidesIdentical) {
        // Проверяем все углы на перпендикулярность
        bool allAnglesRight = true;
        for (int i = 0; i < 4; i++) {
            if (!adjacentSidesPerpendicular[i]) {
                allAnglesRight = false;
                break;
            }
        }

        if (allAnglesRight) {
            return "квадрат";
        } else if (diagonalsIdentical) {
            return "ромб";
        } else {
            return "ромб (не квадрат)";
        }
    }
    else if (oppositeSidesParallel1 && oppositeSidesParallel2) {
        // Проверяем все углы на перпендикулярность
        bool allAnglesRight = true;
        for (int i = 0; i < 4; i++) {
            if (!adjacentSidesPerpendicular[i]) {
                allAnglesRight = false;
                break;
            }
        }

        if (allAnglesRight) {
            return "прямоугольник";
        } else if (oppositeSidesIdentical) {
            return "параллелограмм";
        } else {
            return "параллелограмм (общий случай)";
        }
    }
    else if (oppositeSidesParallel1 || oppositeSidesParallel2) {
        return "трапеция";
    }
    else {
        return "произвольный четырехугольник";
    }
}

// Проверка выпуклости многоугольника
bool checkPolygonConvexity(const vector<GeometryPoint>& polygonVertices) {
    int vertexCount = polygonVertices.size();
    if (vertexCount < 3) return true;

    int orientationSign = 0;

    for (int currentIndex = 0; currentIndex < vertexCount; currentIndex++) {
        GeometryPoint currentPoint = polygonVertices[currentIndex];
        GeometryPoint nextPoint = polygonVertices[(currentIndex + 1) % vertexCount];
        GeometryPoint nextNextPoint = polygonVertices[(currentIndex + 2) % vertexCount];

        double crossProduct =
            (nextPoint.coordinateX - currentPoint.coordinateX) * (nextNextPoint.coordinateY - nextPoint.coordinateY) -
            (nextPoint.coordinateY - currentPoint.coordinateY) * (nextNextPoint.coordinateX - nextPoint.coordinateX);

        if (crossProduct != 0.0) {
            if (orientationSign == 0) {
                orientationSign = (crossProduct > 0) ? 1 : -1;
            }
            else if (orientationSign * crossProduct < 0) {
                return false;
            }
        }
    }

    return true;
}

// Вспомогательные функции для преобразования чисел в строки
string convertDoubleToString(double value) {
    stringstream converter;
    converter << value;
    return converter.str();
}

string convertIntegerToString(int value) {
    stringstream converter;
    converter << value;
    return converter.str();
}

int main() {


    int vertexCount;
    cout << "\n Введите количество вершин фигуры: ";
    cin >> vertexCount;

    if (vertexCount < 2) {
        cout << "Ошибка: фигура должна иметь минимум 2 вершины!" << endl;
        return 1;
    }

    vector<GeometryPoint> shapeVertices(vertexCount);
    cout << "\nВведите координаты вершин (формат: X Y):" << endl;

    for (int vertexIndex = 0; vertexIndex < vertexCount; vertexIndex++) {
        cout << "  Вершина " << vertexIndex + 1 << ": ";
        cin >> shapeVertices[vertexIndex].coordinateX >> shapeVertices[vertexIndex].coordinateY;
    }

    // Определение типа фигуры и вычисление характеристик
    string shapeDescription;
    double boundaryLength, surfaceArea;

    if (vertexCount == 2) {
        // Обработка круга
        double circleRadius = calculatePointDistance(shapeVertices[0], shapeVertices[1]);
        boundaryLength = 2 * MATH_PI * circleRadius;
        surfaceArea = MATH_PI * circleRadius * circleRadius;
        shapeDescription = "Круг (радиус = " + convertDoubleToString(circleRadius) + ")";
    }
    else {
        // Обработка многоугольников
        boundaryLength = calculatePolygonBoundaryLength(shapeVertices);
        surfaceArea = calculatePolygonSurfaceArea(shapeVertices);

        if (vertexCount == 3) {
            // Треугольник
            double sideAB = calculatePointDistance(shapeVertices[0], shapeVertices[1]);
            double sideBC = calculatePointDistance(shapeVertices[1], shapeVertices[2]);
            double sideCA = calculatePointDistance(shapeVertices[2], shapeVertices[0]);

            string triangleClassification = classifyTriangleBySides(sideAB, sideBC, sideCA);
            shapeDescription = "Треугольник (" + triangleClassification + ")";
        }
        else if (vertexCount == 4) {
            // Четырехугольник
            string quadrilateralClassification = identifyQuadrilateralType(shapeVertices);
            shapeDescription = "Четырехугольник (" + quadrilateralClassification + ")";
        }
        else {
            // Многоугольник с произвольным числом вершин
            shapeDescription = "Многоугольник с " + convertIntegerToString(vertexCount) + " вершинами";

            bool isConvex = checkPolygonConvexity(shapeVertices);
            shapeDescription += isConvex ? " (выпуклый)" : " (невыпуклый)";
        }
    }

    // Вывод результатов анализа

    cout << fixed << setprecision(3);
    cout << "\nТип фигуры:  " << shapeDescription << endl;
    cout << "Периметр:    " << boundaryLength << endl;
    cout << "Площадь:     " << surfaceArea << endl;

    // Дополнительная информация
    cout << "\n Количество вершин: " << vertexCount << endl;

    if (vertexCount > 1) {
        double minDistance = calculatePointDistance(shapeVertices[0], shapeVertices[1]);
        double maxDistance = minDistance;

        for (int i = 0; i < vertexCount; i++) {
            for (int j = i + 1; j < vertexCount; j++) {
                double currentDistance = calculatePointDistance(shapeVertices[i], shapeVertices[j]);
                minDistance = min(minDistance, currentDistance);
                maxDistance = max(maxDistance, currentDistance);
            }
        }

        cout << "Минимальное расстояние между вершинами: " << minDistance << endl;
        cout << "Максимальное расстояние между вершинами: " << maxDistance << endl;
    }


    return 0;
}
