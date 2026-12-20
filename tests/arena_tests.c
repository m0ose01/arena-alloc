#include <unity.h>

#include <arena.h>

#undef RUN_TEST
#define RUN_TEST(f) \
	do { \
		Unity.CurrentTestName = #f; \
		if (UnityTestMatches()) \
		{ \
			UnityDefaultTestRun(f, #f, __LINE__); \
		} \
	} while (0)

void setUp(void) { }

void tearDown(void) { }

static void test_new_arena(void)
{
	Arena *new_arena = arena_new(512);
	TEST_ASSERT_NOT_NULL(new_arena);
	arena_free(new_arena);
}

static void test_first_arena_alloc(void)
{
	Arena *new_arena = arena_new(512);
	TEST_ASSERT_NOT_NULL(new_arena);

	unsigned char *bytes = arena_alloc(new_arena, 256, 4);
	TEST_ASSERT_NOT_NULL(bytes);
	arena_free(new_arena);
}

static void test_arena_overflow(void)
{
	Arena *new_arena = arena_new(512);
	TEST_ASSERT_NOT_NULL(new_arena);

	unsigned char *bytes = arena_alloc(new_arena, 1024, 1);
	TEST_ASSERT_NOT_NULL(bytes);
	arena_free(new_arena);
}

static void test_arena_multiple_overflow(void)
{
	Arena *new_arena = arena_new(512);
	TEST_ASSERT_NOT_NULL(new_arena);

	// the first region is already allocated, hence the -1.
	for (int ii = 0; ii < (MAX_REGIONS - 1); ii++)
	{
		// we increase the allocation by one each time, to ensure it overflows
		unsigned char *bytes = arena_alloc(new_arena, 1024 + ii, 1);
		TEST_ASSERT_NOT_NULL(bytes);
	}

	arena_free(new_arena);
}

static void test_arena_null_after_overflow(void)
{
	Arena *new_arena = arena_new(512);
	TEST_ASSERT_NOT_NULL(new_arena);

	// the first region is already allocated, hence the -1.
	for (int ii = 0; ii < (MAX_REGIONS - 1); ii++)
	{
		// we increase the allocation by one each time, to ensure it overflows
		unsigned char *bytes = arena_alloc(new_arena, 1024 + ii, 1);
		TEST_ASSERT_NOT_NULL(bytes);
	}

	unsigned char *bytes = arena_alloc(new_arena, 1024 + (MAX_REGIONS - 1), 1);
	TEST_ASSERT_NULL(bytes);

	arena_free(new_arena);
}

static void test_arena_alloc_after_reset(void)
{
	Arena *new_arena = arena_new(512);
	TEST_ASSERT_NOT_NULL(new_arena);

	unsigned char *bytes = arena_alloc(new_arena, 256, 1);
	TEST_ASSERT_NOT_NULL(bytes);

	arena_reset(new_arena);

	unsigned char *new_bytes = arena_alloc(new_arena, 256, 1);
	TEST_ASSERT_NOT_NULL(new_bytes);

	arena_free(new_arena);
}

static void test_arena_alloc_with_reuse_after_reset(void)
{
	Arena *new_arena = arena_new(512);
	TEST_ASSERT_NOT_NULL(new_arena);

	unsigned char *bytes = arena_alloc(new_arena, 256, 1);
	TEST_ASSERT_NOT_NULL(bytes);

	arena_reset(new_arena);

	unsigned char *new_bytes = arena_alloc(new_arena, 256, 1);
	TEST_ASSERT_NOT_NULL(new_bytes);

	arena_free(new_arena);
}

static void test_arena_alloc_with_reuse_after_overflow_and_reset(void)
{
	Arena *new_arena = arena_new(512);
	TEST_ASSERT_NOT_NULL(new_arena);

	unsigned char *bytes = arena_alloc(new_arena, 256, 1);
	TEST_ASSERT_NOT_NULL(bytes);

	arena_reset(new_arena);

	unsigned char *new_bytes = arena_alloc(new_arena, 256, 1);
	TEST_ASSERT_NOT_NULL(new_bytes);

	arena_free(new_arena);
}

static void test_arena_alloc_with_reuse_then_overflow_after_overflow_and_reset(void)
{
	Arena *new_arena = arena_new(512);
	TEST_ASSERT_NOT_NULL(new_arena);

	unsigned char *bytes = arena_alloc(new_arena, 64, 1);
	TEST_ASSERT_NOT_NULL(bytes);

	arena_reset(new_arena);

	unsigned char *new_bytes = arena_alloc(new_arena, 64, 1);
	TEST_ASSERT_NOT_NULL(new_bytes);

	unsigned char *more_bytes = arena_alloc(new_arena, 1024, 1);
	TEST_ASSERT_NOT_NULL(new_bytes);
	(void)more_bytes;

	arena_free(new_arena);
}

static void test_arena_alloc_with_overflow_after_reset(void)
{
	Arena *new_arena = arena_new(512);
	TEST_ASSERT_NOT_NULL(new_arena);

	unsigned char *bytes = arena_alloc(new_arena, 768, 1);
	TEST_ASSERT_NOT_NULL(bytes);

	arena_reset(new_arena);

	unsigned char *new_bytes = arena_alloc(new_arena, 1024, 1);
	TEST_ASSERT_NOT_NULL(new_bytes);

	arena_free(new_arena);
}

static void test_arena_alloc_with_multiple_overflow_after_reset(void)
{
	Arena *new_arena = arena_new(512);
	TEST_ASSERT_NOT_NULL(new_arena);

	unsigned char *bytes = arena_alloc(new_arena, 768, 1);
	TEST_ASSERT_NOT_NULL(bytes);

	arena_reset(new_arena);

	for (int ii = 0; ii < (3); ii++)
	{
		unsigned char *new_bytes = arena_alloc(new_arena, 1024 + ii, 1);
		TEST_ASSERT_NOT_NULL(new_bytes);
	}

	arena_free(new_arena);
}

int main(int argc, char *argv[])
{
	UNITY_BEGIN();

	if (UnityParseOptions(argc, argv) != 0)
	{
		return 1;
	}

	RUN_TEST(test_new_arena);
	RUN_TEST(test_first_arena_alloc);
	RUN_TEST(test_arena_overflow);
	RUN_TEST(test_arena_null_after_overflow);
	RUN_TEST(test_arena_multiple_overflow);
	RUN_TEST(test_arena_alloc_after_reset);
	RUN_TEST(test_arena_alloc_with_overflow_after_reset);
	RUN_TEST(test_arena_alloc_with_multiple_overflow_after_reset);
	RUN_TEST(test_arena_alloc_with_reuse_after_reset);
	RUN_TEST(test_arena_alloc_with_reuse_after_overflow_and_reset);
	RUN_TEST(test_arena_alloc_with_reuse_then_overflow_after_overflow_and_reset);

	return UNITY_END();
}
