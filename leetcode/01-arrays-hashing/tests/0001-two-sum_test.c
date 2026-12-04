// SPDX-License-Identifier: MIT
/*
 * Host test cho 0001-two-sum.c. Chấp nhận mọi cặp chỉ số hợp lệ, theo
 * bất kỳ thứ tự nào. Chạy: make check
 */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int *twoSum(int *nums, int numsSize, int target, int *returnSize);

static int failures;

static void run(const char *name, int *nums, int n, int target)
{
	int rs = -1;
	int *r = twoSum(nums, n, target, &rs);
	const char *why = NULL;

	if (!r)
		why = "trả về NULL";
	else if (rs != 2)
		why = "*returnSize != 2";
	else if (r[0] < 0 || r[0] >= n || r[1] < 0 || r[1] >= n)
		why = "chỉ số ngoài mảng";
	else if (r[0] == r[1])
		why = "dùng cùng một phần tử hai lần";
	else if ((long long)nums[r[0]] + nums[r[1]] != target)
		why = "tổng không bằng target";

	if (why) {
		failures++;
		printf("FAIL %-28s %s\n", name, why);
	} else {
		printf("PASS %-28s [%d, %d]\n", name, r[0], r[1]);
	}
	free(r);
}

int main(void)
{
	int a[] = { 2, 7, 11, 15 };
	int b[] = { 3, 2, 4 };
	int c[] = { 3, 3 };
	int d[] = { -3, 4, 3, 90 };
	int e[] = { 0, 4, 3, 0 };
	int f[] = { 1, 5, 9, 13, 21, 8 };
	int g[] = { -1000000000, 7, 1000000000 };
	int h[] = { 1000000000, 999999999, 5 };

	run("example 1", a, 4, 9);
	run("example 2 (không lấy 3+3)", b, 3, 6);
	run("duplicates", c, 2, 6);
	run("negative + positive", d, 4, 0);
	run("zeros", e, 4, 0);
	run("pair at both ends", f, 6, 9);
	run("min + max value", g, 3, 0);
	run("large sum, no overflow", h, 3, 1999999999);

	/* Biên kích thước: n = 10^4, đáp án ở hai phần tử cuối. */
	enum { N = 10000 };
	static int big[N];
	for (int i = 0; i < N; i++)
		big[i] = 10 + 2 * i; /* số chẵn >= 10: không cặp nào ra 3 */
	big[N - 2] = 1;
	big[N - 1] = 2;
	run("n = 10^4, answer at end", big, N, 3); /* nghiệm duy nhất */

	printf("%s: %d failure(s)\n", failures ? "FAILED" : "OK", failures);
	return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
