#include <iostream>
#include "BSpline.h"

int main() {
	Eigen::Matrix<double, 2, 5> cPoints;
	cPoints << 100, 200, 300, 400, 500,
			   300, 400, 100, 600, 300;
	cout << "cPoints:" << endl << cPoints << endl;
	// 控制点数 > 次数，n + 1 > k - 1
	int n = 4;
	int k = 3;
	// flag 1: 均匀B样条
	//	    2: 准均匀B样条 : 起点和终点有k个重复度，k是k阶的k
	//		3: 非均匀B样条
	int flag = 2;

	Bspline* myspline = new Bspline(n, k, cPoints);
	myspline->BSplineCurve(flag);

	waitKey(0);
	return 0;
}