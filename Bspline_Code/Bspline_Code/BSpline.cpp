#include "BSpline.h"

Bspline::Bspline(int n, int k, Eigen::Matrix<double, 2, Eigen::Dynamic> cPoints) {
	this->_cPoints = cPoints;
	this->_k = k;
	this->_n = n;
}

vector<double> Bspline::linspace(double begin, double end, int points) {
	vector<double> result;

	double scale = (end - begin) / (double(points) - 1);
	for (int i = 0; i < points; ++i) {
		double temp = begin + scale * i;
		result.push_back(temp);
	}
	return result;
}

vector<double> Bspline::linspace(double begin, double end, double interval) {
	vector<double> result;

	double temp = begin;
	while (temp <= end) {
		result.push_back(temp);
		temp += interval;
	}
	return result;
}

void Bspline::BSplineCurve(int flag) {
	// WINDOW_NORMAL：窗口属性，允许手动调整窗口大小（若用 WINDOW_AUTOSIZE 则窗口大小固定为图像尺寸）
	namedWindow("UniformBSpline", WINDOW_NORMAL); // 窗口名称，窗口属性

	// 8U = 每个通道用 8 位无符号整数（0~255）存储，C3 = 3 个通道（RGB 彩色图像），图像初始化颜色：RGB 三通道均为 255，即白色背景
	Mat figure(640, 640, CV_8UC3, Scalar(255, 255, 255)); // 图像尺寸，图像数据类型，图像初始化颜色

	//	产生节点向量  个数等于  n+k+1
	vector<double> knotvector;
	switch (flag) {
	case 1:
		knotvector = linspace(0, 1, this->_k + this->_n + 1);
		break;
	case 2: // 准均匀B样条，两端节点重复、中间节点均匀分布，特点是能让 B 样条曲线的端点精确通过首尾控制点
		vector<double> temp(_k - 1, 0); //  生成前端重复节点（全为 0）
		vector<double> temp3(_k - 1, 1); // 生成后端重复节点（全为 1）
		knotvector.insert(knotvector.end(), temp.begin(), temp.end());
		if (_n - _k + 3 > 1) {
			vector<double> temp2 = linspace(0, 1, _n - _k + 3);
			knotvector.insert(knotvector.end(), temp2.begin(), temp2.end());
		}
		knotvector.insert(knotvector.end(), temp3.begin(), temp3.end());
		break;
	}

	// 输出节点向量
	cout << "节点向量为：" << endl;
	for (int i = 0; i < knotvector.size(); ++i) {
		cout << knotvector[i] << " ";
		if (i == knotvector.size() - 1) cout << endl;
	}

	Eigen::Matrix<double, Eigen::Dynamic, 1> Nik;
	int cols = _cPoints.cols();
	Nik.resize(cols, 1);
	//	B样条基函数的定义区间
	double tk_1 = knotvector[_k - 1];
	double tn_plus_1 = knotvector[_n + 1];

	cout << endl;
	printf("%d阶B样条曲线的定义区间为[%f, %f]\n", _k, tk_1, tn_plus_1);
	cout << endl;

	//	在定义的区间上一个值一个值算出来
	vector<double> t_values = linspace(tk_1, tn_plus_1, 0.01);
	vector<double>::iterator it2 = t_values.begin();
	while (it2 != t_values.end()) {
		for (int i = 0; i < _n + 1; ++i) {
			Nik(i, 0) = BaseFunction(i, _k, knotvector, *it2);
		}
		Eigen::Matrix<double, 2, 1> point = _cPoints * Nik;
		// img, center, radius, color, thickness
		circle(figure, Point(int(point(0, 0)), int(point(1, 0))), 2, Scalar(255, 0, 0), -1);
		it2++;
	}

	// 画点
	for (int i = 0; i < _n + 1; i++) {
		Point temp;
		temp.x = int(_cPoints(0, i));
		temp.y = int(_cPoints(1, i));
		circle(figure, temp, 5, Scalar(0, 10, 0), -1);
	}

	// 连线
	for (int i = 0; i < _n; ++i) {
		Point temp1, temp2;
		temp1.x = int(_cPoints(0, i));
		temp1.y = int(_cPoints(1, i));
		temp2.x = int(_cPoints(0, i + 1));
		temp2.y = int(_cPoints(1, i + 1));
		line(figure, temp1, temp2, Scalar(0, 0, 255), 2);
	}

	imshow("UniformBSpline", figure);
}

double Bspline::BaseFunction(int i, int k, vector<double>& knotvector, double t_value) {
	// 如果是1阶，0次
	if (k == 1) {
		if (t_value >= knotvector[i] && t_value <= knotvector[i + 1]) {
			return 1.0;
		}
		else {
			return 0.0;
		}
	}
	else {
		double Length_i = knotvector[i + k - 1] - knotvector[i];
		double Length_i_1 = knotvector[i + k] - knotvector[i + 1];
		Length_i = Length_i == 0 ? 1.0 : Length_i;
		Length_i_1 = Length_i_1 == 0 ? 1.0 : Length_i_1;

		// 递推公式
		double result = (t_value - knotvector[i]) / Length_i * BaseFunction(i, k - 1, knotvector, t_value) +
			(knotvector[i + k] - t_value) / Length_i_1 * BaseFunction(i + 1, k - 1, knotvector, t_value);
		return result;
	}
}