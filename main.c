#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void matrix_print(int r, int c, double *mat);
int matrix_rref(int r, int c, double *mat);

int main(void)
{
	double matrix[10][10] = {0};
	int row, column, ch;

	printf("行列の行数と列数を10以下で入力してください。\n行数：");
	fflush(stdout);
	scanf("%d", &row);
	if ((row < 1) || (row > 10)) {
		printf("不適な入力です。");
		return -1;
	}

	printf("列数：");
	fflush(stdout);
	scanf("%d", &column);
	if ((column < 1) || (column > 10)) {
		printf("不適な入力です。");
		return -1;
	}

	for (int i = 0; i < row; i++) {
		for (int j = 0; j < column; j++) {
			printf("matrix(%d, %d) = ", (i + 1), (j + 1));
			fflush(stdout);
			scanf("%lf", &matrix[i][j]);
		}
	}

	printf("入力された行列\n");
	matrix_print(row, column, &matrix[0][0]);

	matrix_rref(row, column, &matrix[0][0]);

	printf("簡約化すると…\n");
	matrix_print(row, column, &matrix[0][0]);

	printf("任意のキーを押すと終了します。");

	while ((ch = getchar()) != '\n' && ch != EOF) {}
	getchar();
	return 0;
}



void matrix_print(int r, int c, double *mat) {
	printf("\n");
	for (int i = 0; i < r; i++) {
		for (int j = 0; j < c; j++) {
			printf("%10.2f ", *(mat + (10 * i) + j));
		}
		printf("\n");
	}
	printf("\n");
}

int matrix_rref(int r, int c, double *mat) {
	int temp_row = 0, temp_column = 0, i2 = 0;
	double temp;

	for (int i = 0; i < r; i++) {
		temp = 0;

		for (int k = i2; k < c; k++) {
			for (int j = i; j < r; j++) {
				if (*(mat + 10 * j + k) != 0) {
					temp_row = j;
					temp_column = k;
					temp = 1;
					break;
				}
			}
			if (temp == 1) {
				break;
			}
		}

		if (temp == 0) {
			return 0;
		}

		for (int j = 0; j < c; j++) {
			temp = *(mat + 10 * i + j);
			*(mat + 10 * i + j) = *(mat + 10 * temp_row + j);
			*(mat + 10 * temp_row + j) = temp;
		}

		temp = *(mat + 10 * i + temp_column);

		for (int j = 0; j < c; j++) {
			*(mat + 10 * i + j) = *(mat + 10 * i + j) / temp;
		}

		for (int j = 0; j < r; j++) {
			temp = *(mat + 10 * j + temp_column);

			for (int k = 0; k < c; k++) {
				if (j == i) {
					if ((*(mat + 10 * j + k) < 1e-6) && (*(mat + 10 * j + k) > -1e-6)) {
						*(mat + 10 * j + k) = 0;
					}
				}
				else {
					*(mat + 10 * j + k) = *(mat + 10 * j + k) - temp * (*(mat + 10 * i + k));
					if ((*(mat + 10 * j + k) < 1e-6) && (*(mat + 10 * j + k) > -1e-6)) {
						*(mat + 10 * j + k) = 0;
					}
				}
			}
		}
		i2 = temp_column + 1;
	}
	return 0;
}