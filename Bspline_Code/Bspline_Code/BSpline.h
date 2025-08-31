#ifndef BSPLINE_H
#define BSPLINE_H // 与 #pragma once 用法一致

#include <iostream>
#include <opencv2/opencv.hpp>
#include <Eigen/Dense>
#include <vector>

using namespace std;
using namespace cv;

class Bspline {
public:
	// n：控制点数-1，k：阶数=次数+1，2 行、动态列数的 Eigen 矩阵，第 0 行：所有控制点的 x 坐标；第 1 行：所有控制点的 y 坐标；
	// 列数 = 控制点数（即 n + 1），动态列数设计支持任意数量的控制点输入。
	Bspline(int n, int k, Eigen::Matrix<double, 2, Eigen::Dynamic> cPoint);

	// 静态函数特性：属于类本身，而非类的实例，调用时无需创建 Bspline 对象，可直接通过 Bspline::linspace(...) 调用。
	static vector<double> linspace(double begin, double end, int points); // 按 “指定点数” 生成等间隔序列，步长 = (end - begin) / (points - 1)
	static vector<double> linspace(double begin, double end, double interval); // 按 “指定步长” 生成序列，点数 = (end - begin) /interval + 1

	void BSplineCurve(int flag);
	
	double BaseFunction(int i, int k, vector<double>& knotvector, double t_value);

public:
	Eigen::Matrix2Xd _cPoints; // Matrix2Xd 是 Eigen 预定义别名
	int _n;
	int _k;
};



#endif // !BSPLINE_H
