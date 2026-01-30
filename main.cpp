#include <iostream>
#include <cstdint>
#include <iomanip>

using namespace std;

int main()
{
	// calculate array size and configuration variables
	uint64_t n = 1000000;  // number of digits to calculate
	uint64_t chunkSize = 9; // how many digits we want to calculate at a time
	uint64_t len = 10 * n / 3;
	uint64_t base = 1;
	for (int i = 0; i < chunkSize; ++i) base *= 10;

	// allocate memory
	uint64_t* a = new uint64_t[len];
	for (int i = 0; i < len; ++i) a[i] = 2;

	// pre-declare all variables
	uint64_t nines = 0;
	uint64_t predigit = 0;
	uint64_t i, j, k, den, q, r;
	for (i = 0; i <= n; i += chunkSize)
	{
		// multiply by base
		for (j = 0; j < len; ++j) a[j] *= base;

		// divide, mod, and shift
		for (j = len - 1; j > 0; --j)
		{
			den = (2 * j + 1);

			q = a[j] / den;
			r = a[j] % den;

			a[j] = r;
			a[j - 1] += j * q;
		}

		// extract base-b digit
		q = a[0] / base;
		a[0] %= base;

		// propagate carries if necessary
		if (q == base - 1) ++nines;
		else if (q == base)
		{
			cout << setw(chunkSize) << setfill('0') << predigit + 1;
			for (int i = 0; i < nines; ++i) cout << setw(chunkSize) << setfill('0') << '0';
			nines = 0;
			predigit = 0;
		}
		else
		{
			cout << setw(chunkSize) << setfill('0') << predigit;
			predigit = q;
			for (; nines; --nines) cout << setw(chunkSize) << setfill('9') << '9';
		}

		// make sure we format the first chunk correctly
		if (i <= chunkSize)
		{
			for (j = 0; j < chunkSize; ++j) cout << "\b";
			if (i == chunkSize) cout << "3.";
		}
	}

	// output the last chunk
	cout << setw(chunkSize) << setfill('0') << predigit << endl;

	// deallocate memory
	delete[] a;

	// end program
	return 0;
}
