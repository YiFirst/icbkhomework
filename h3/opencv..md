1,图像在 OpenCV 中以离散的方式存储
2,mat是一种数据类型,存储中的是一种矩阵的数据

3,mat类的构成,矩阵头和数据
  1矩阵头存储了尺寸、行数、列数、数据类型、通道数、引用次数
4,MAT 存储的数据,OpenCV 中规定的数据类型，cv_8u无符号整数,cv_8s8位符号整数......
5,mat创建
cv::Mat:( int rows,
                  int cola,
                  int type
                )
  rows构造矩阵的行数
  cols矩阵的列数
  type矩阵中的数据类型
cv::Mat:Mat(Size size
                        int type
                        )
size:2d数组变量尺寸通过 Size（cols,rows)进行赋值
type:与前面尺寸一致
cv::Mat:Mat(const Mat & m,const range & rowRange,const Range & colRange =::all())
rowRange:在已有矩阵中截取行数范围是一个 range 变量,Rang(2,5)
colRange同理
mat矩阵常用属性
cols,rows,step,elesize,total,channels
Mat读取
at(int row, int col)
