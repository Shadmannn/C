/*
 * C has a shorthand for the common pattern where a variable appears
 * on both sides of an assignment.
 *
 *     i = i + 2;
 *
 * can be written as
 *
 *     i += 2;
 *
 * The operator += is called an assignment operator. It reads as
 * "add 2 to i". The left side is not repeated, and the compiler is
 * told exactly what to do: read i, add 2, store back into i.
 *
 * Most binary operators have a matching assignment form. A binary
 * operator is one that has a left operand and a right operand, like
 * + or *.
 *
 *     +=    -=    *=    /=    %=
 *     <<=   >>=   &=    ^=    |=
 *
 * The general rule:
 *
 *     expr1 op= expr2
 *
 * is the same as
 *
 *     expr1 = (expr1) op (expr2)
 *
 * with one important difference: expr1 is evaluated only once. This
 * matters when expr1 is a complicated expression like an array
 * access or a pointer dereference.
 *
 * Look at the parentheses around expr2. They are not optional. The
 * right side is treated as a whole.
 *
 *     x *= y + 1;
 *
 * means
 *
 *     x = x * (y + 1);
 *
 * not
 *
 *     x = x * y + 1;
 *
 * This is a common trap. Without the parentheses, * would bind
 * tighter than + and the meaning would change. The rule is:
 * everything on the right of the assignment operator becomes one
 * unit.
 *
 * Why the assignment operators exist.
 *
 * The first reason is conciseness. Instead of writing
 *
 *     i = i + 2;
 *
 * you write
 *
 *     i += 2;
 *
 * Fewer characters, same meaning. For a variable with a long name
 * like this next one, the savings are much bigger:
 *
 *     yyval[yypv[p3 + p4] + yypv[p1]] += 2;
 *
 * The same thing without the assignment operator would be:
 *
 *     yyval[yypv[p3 + p4] + yypv[p1]] =
 *         yyval[yypv[p3 + p4] + yypv[p1]] + 2;
 *
 * The reader has to check that the two long expressions really are
 * the same. One typo in one of them and the code silently does the
 * wrong thing. With +=, the compiler evaluates the address once and
 * uses it once. No chance of a mismatch.
 *
 * The second reason is that this is how people think. We say "add 2
 * to i", not "take i, add 2 to it, then put the result back into i".
 * The assignment operator matches the way we describe the operation
 * out loud.
 *
 * The third reason is that the compiler can often produce better
 * code. It knows the address of expr1 is computed once and reused.
 *
 * The assignment expression also has a value.
 *
 * An assignment is not just a statement. It is an expression, and
 * like every expression it has a value. The value of
 *
 *     i = 5;
 *
 * is 5. That is the value that was stored. This is why you can chain
 * assignments:
 *
 *     a = b = c = 0;
 *
 * This is read from right to left. c becomes 0, then b gets the
 * value of (c = 0) which is 0, then a gets the value of (b = 0)
 * which is 0. All three end up as 0.
 *
 * The most famous use of assignment-as-expression is in a while loop:
 *
 *     while ((c = getchar()) != EOF)
 *         putchar(c);
 *
 * The assignment c = getchar() is evaluated first, its value is the
 * character that was read, and that value is compared with EOF. The
 * extra parentheses around the assignment are required. Without them,
 * the != would be evaluated first, because != has higher precedence
 * than =.
 *
 * The same is true for the compound assignment operators. This is
 * legal, though unusual:
 *
 *     while ((c = getchar()) != EOF)
 *         count += (c == '\n');
 *
 * Here count is incremented only when c is a newline. Because c == '\n'
 * evaluates to 1 or 0, adding it to count works as a conditional
 * increment. But this is clever code, and clever code is hard to read.
 * Write it as an if statement instead. Kernel style says "avoid
 * tricky expressions".
 *
 * The type and value of an assignment expression are the type and
 * value of the left operand after the assignment.
 *
 *     int i;
 *     float f;
 *
 *     i = 3.7;     -- i is 3, the value of the expression is 3 (int) 
 *     f = 2;       -- f is 2.0, the value of the expression is 2.0 
 *
 * This matters in expressions like
 *
 *     (i = 3.7) + 1;
 *
 * which is 4, not 4.7, because the type of (i = 3.7) is int.
 *
 * The bitcount example.
 *
 * The K&R book uses bitcount to show the assignment operator in
 * action:
 *
 *     int bitcount(unsigned x)
 *     {
 *         int b;
 *
 *         for (b = 0; x != 0; x >>= 1)
 *             if (x & 01)
 *                 b++;
 *         return b;
 *     }
 *
 * The loop uses x >>= 1 to shift x right by one bit each iteration.
 * This is the same as x = x >> 1, but shorter and clearer. The
 * variable x is declared as unsigned so that right-shifting always
 * fills in zeros from the top, regardless of the machine. On a
 * signed value, right shift may fill with the sign bit, which would
 * never terminate.
 *
 * Why a kernel developer uses assignment operators.
 *
 * In kernel code, compound assignment is everywhere. Examples:
 *
 *     counter++;
 *     flags |= IRQ_ENABLE;
 *     flags &= ~IRQ_ENABLE;
 *     len -= 4;
 *     offset += PAGE_SIZE;
 *     ptr += 1;
 *     sum += sample;
 *
 * A very common kernel pattern:
 *
 *     unsigned long flags;
 *
 *     spin_lock_irqsave(&lock, flags);
 *     counter++;
 *     spin_unlock_irqrestore(&lock, flags);
 *
 * The ++ is a compound assignment in disguise. Every counter update
 * is a compound assignment.
 *
 * Why a security person cares.
 *
 * Two classes of bug.
 *
 * Wrong operator combined with the shorthand. If you write
 *
 *     x += 1;
 *
 * when you meant
 *
 *     x *= 1;
 *
 * the code compiles fine and is silently wrong. The compiler will not
 * catch it. Tests may not catch it if the difference only shows for
 * certain values of x.
 *
 * Missing parentheses on the right. If you write
 *
 *     x *= y + 1;
 *
 * thinking it means
 *
 *     x = x * y + 1;
 *
 * you get the wrong answer. The += family always groups the right
 * side into one expression.
 *
 * Integer overflow with compound assignment. If x is unsigned and
 * near its maximum, x += 1 wraps to zero. If x is signed and near
 * its maximum, x += 1 is undefined behavior. Neither is caught by
 * the compiler. Security-critical code must check ranges explicitly
 * before doing the addition.
 *
 * The famous case is a length field that wraps to a small value, so
 * a later bounds check thinks the input is small when it is actually
 * huge. This class of bug has caused real CVEs.
 *
 * A very common compiler warning:
 *
 *     x = x;
 *
 * Most compilers warn about this. A few also warn about
 *
 *     x += 0;
 *
 * because it usually indicates a typo where a different variable or
 * a different operation was intended.
 *
 * Exercise 2-9.
 *
 * In a two's complement number system, x &= (x - 1) clears the
 * rightmost 1-bit of x. Explain why, and use this to write a faster
 * bitcount.
 *
 * Why it works. Look at a few examples, writing x in binary and
 * marking the rightmost 1-bit with a caret.
 *
 *     x = 0b10110000       rightmost 1 is at position 4
 *     x - 1 = 0b10101111   subtracting 1 flips that 1 to 0 and
 *                          flips all lower 0s to 1s
 *
 * Bitwise AND:
 *
 *     0b10110000
 *   & 0b10101111
 *   ------------
 *     0b10100000       the rightmost 1-bit is gone
 *
 * Why subtracting 1 does this: to subtract 1 from a binary number,
 * you flip the rightmost 1 to 0 and flip every bit to its right from
 * 0 to 1. The AND then clears those bits because the original x had
 * 0s there. The result is x with its rightmost 1-bit removed.
 *
 * Two more examples.
 *
 *     x = 0b10110100
 *     x - 1 = 0b10110011
 *     x & (x - 1) = 0b10110000   (rightmost 1 cleared)
 *
 *     x = 0b10000000
 *     x - 1 = 0b01111111
 *     x & (x - 1) = 0b00000000   (only 1-bit was at position 7)
 *
 * Now the fast bitcount. Instead of checking each bit, we clear the
 * lowest set bit and count how many times we can do that. The number
 * of iterations equals the number of set bits.
 *
 *     int bitcount_fast(unsigned x)
 *     {
 *         int b;
 *
 *         for (b = 0; x != 0; x &= (x - 1))
 *             b++;
 *         return b;
 *     }
 *
 * Compare with the K&R version:
 *
 *     for (b = 0; x != 0; x >>= 1)     one iteration per bit
 *     for (b = 0; x != 0; x &= x - 1)  one iteration per set bit
 *
 * For a 32-bit value with only a few 1-bits, the second version is
 * much faster. For all-ones, both versions do the same number of
 * iterations. On average, the fast version wins.
 *
 * This trick is used in real code. Kernels and libraries often
 * provide it as popcount or under names like hweight in Linux.
 */

#include <stdio.h>

static int bitcount_slow(unsigned int x)
{
	int b;

	for (b = 0; x != 0; x >>= 1)
		if (x & 01)
			b++;
	return b;
}

static int bitcount_fast(unsigned int x)
{
	int b;

	for (b = 0; x != 0; x &= (x - 1))
		b++;
	return b;
}

int main(void)
{
	unsigned int samples[] = {
		0u, 1u, 2u, 3u, 7u, 0xFFu,
		0x80000000u, 0xFFFFFFFFu, 0xAAAAAAAAu
	};
	int i;
	int n = sizeof(samples) / sizeof(samples[0]);

	printf("value        slow  fast\n");
	for (i = 0; i < n; i++) {
		unsigned int v = samples[i];

		printf("0x%08X   %4d  %4d\n",
		       v, bitcount_slow(v), bitcount_fast(v));
	}

	/*
	 * A small compound assignment demo.
	 */
	printf("\n");
	int x = 10;
	printf("x = %d\n", x);
	x += 5;
	printf("after x += 5 : %d\n", x);
	x *= 2;
	printf("after x *= 2 : %d\n", x);
	x >>= 1;
	printf("after x >>= 1: %d\n", x);

	/*
	 * Parentheses matter.
	 */
	x = 10;
	x *= 3 + 1;
	printf("\nx = 10; x *= 3 + 1; gives %d\n", x);
	printf("(this is 10 * (3 + 1) = 40, not 10 * 3 + 1 = 31)\n");

	return 0;
}