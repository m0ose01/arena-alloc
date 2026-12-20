#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include <arena.h>
#include <arena_string.h>
#include <arena_hashtable.h>
#include <arena_array.h>

DEFINE_ARRAY(I32Array, int32_t)

typedef struct MyData
{
	char name[5];
	int nums[8];
} MyData;

Arena *string_arena = NULL;
const size_t default_alignment = 8;

DEFINE_STRING_ALLOCATOR_FUNCTIONS(context, string_arena)

int main(void)
{
	Arena *my_memory = arena_new(sizeof(MyData) * 2);

	MyData *my_data = arena_alloc(my_memory, sizeof(MyData), sizeof(long long));
	if (my_data == NULL)
	{
		printf("Could not allocate from arena\n");
		return 1;
	}
	MyData *my_data_2 = arena_alloc(my_memory, sizeof(MyData), sizeof(long long));
	if (my_data_2 == NULL)
	{
		printf("Could not allocate from arena\n");
		return 1;
	}
	char *hi = "hiii";
	for (int ii = 0; ii < 5; ii++)
	{
		my_data->name[ii] = hi[ii];
		my_data_2->name[ii] = hi[ii];
	}
	for (int ii = 0; ii < 8; ii++)
	{
		my_data->nums[ii] = (8 - 1) - ii;
		my_data_2->nums[ii] = ii;
	}

	printf("%i\n", my_data->nums[7]);
	printf("%s\n", my_data_2->name);

	arena_reset(my_memory);

	char *my_new_data = arena_alloc(my_memory, sizeof(char) * 8, sizeof(long long));
	for (int ii = 0; ii < 8; ii++)
	{
		my_new_data[ii] = 'A' + ii;
	}
	my_new_data[8] = '\0';
	printf("%s\n", my_new_data);

	Arena *large_arena = arena_new(sizeof(char) * (26 + 1) * 15);

	char *str;
	for (int ii = 0; ii < 100; ii++)
	{
		arena_reset(large_arena);
		const int count = sizeof(char) * (26);
		str = arena_alloc(large_arena, count, sizeof(char));
		if (str == NULL)
		{
			fprintf(stderr, "Error: could not allocate from arena.\n");
			break;
		}
		for (int jj = 0; jj < count; jj++)
		{
			str[jj] = 'A' + (jj % 26);
		}
		str[count - 1] = '\0';
	}

	arena_free(my_memory);
	arena_free(large_arena);

	string_arena = arena_new(8192);

	String text = context_string_new_from_slice(
			SLICE_FROM_STATIC_STRING("Lorem ipsum dolor sit amet, consectetur adipiscing elit. Proin mollis nulla ut justo efficitur, interdum pretium felis congue. Morbi et elit eu eros faucibus pulvinar sit amet in dolor. Sed feugiat, odio ut viverra consectetur, magna ante laoreet enim, non pulvinar est dui id diam. Nulla at mi laoreet, tempus enim a, ultricies purus. Nam sollicitudin est a enim euismod sollicitudin. Donec tristique mauris id erat gravida, a congue ligula pellentesque. Aenean in aliquet tellus. Nunc ac facilisis erat. Vivamus mollis hendrerit pulvinar. Vestibulum ante nunc, mattis vel purus nec, fringilla ullamcorper lorem. Vestibulum in ex a velit congue tristique. Duis quis accumsan mauris. Curabitur non varius quam, non rutrum urna. Mauris a mi et erat dictum vehicula non vulputate nunc. Duis aliquam diam sit amet urna rutrum, ac ultrices neque commodo. In tincidunt suscipit lacus. Suspendisse eu gravida arcu. Duis posuere, purus non tempor blandit, mi metus placerat sem, at lacinia velit ante vel est. Donec mi nulla, malesuada id enim vehicula, semper volutpat risus. Praesent congue, ipsum eget imperdiet tincidunt, libero libero aliquet velit, vitae cursus dui massa non eros. Donec eu sollicitudin mi. Nullam nec sagittis libero. Maecenas a ex neque. Curabitur ac vehicula risus. Mauris id orci eget ante bibendum tempus. Ut dictum auctor odio, ac consectetur purus porttitor at. Sed sed lacus non quam egestas semper sit amet a nibh. Nam tempor justo eu ex tempus tempor. Aliquam vehicula ante sit amet mi rutrum, non vehicula ligula posuere. Duis pretium consectetur vehicula. Aliquam vestibulum porttitor elementum. Vestibulum molestie vel augue sit amet pellentesque. Integer vitae sapien ac sapien interdum ornare sit amet eu enim. Nullam lacinia tellus sed augue convallis ultricies. Integer vitae massa ac lectus porta efficitur vitae ut nulla. Vivamus non pharetra dolor. Aenean rutrum urna at egestas varius. Interdum et malesuada fames ac ante ipsum primis in faucibus. Nunc tempus non nisi eu imperdiet. Etiam ullamcorper, lacus eu convallis finibus, est odio laoreet nulla, malesuada consectetur ex elit in neque. Vestibulum sollicitudin augue sit amet ipsum vestibulum iaculis. Cras venenatis semper ultricies. Aliquam erat volutpat. Duis quis tortor eget augue pharetra varius. Nulla imperdiet tempus ipsum id tristique. Nullam imperdiet condimentum lacus quis porta. Ut ut imperdiet mauris. Aliquam erat volutpat. In mattis auctor scelerisque. Cras vel molestie augue, ac dapibus metus. Orci varius natoque penatibus et magnis dis parturient montes, nascetur ridiculus mus. In maximus eros bibendum risus lacinia, sed rutrum ipsum porta. Vivamus faucibus porttitor tortor, quis sagittis sapien vestibulum in. Aenean a eros non velit cursus porta.")
			);

	char last_char = 'b';
	int success = string_pop(&text, &last_char);
	if (success != 0)
	{
		fprintf(stderr, "Error: could not pop char\n");
		return -1;
	}

	fprintf(stdout, "%.*s\n", STRING_FORMAT(text));
	fprintf(stdout, "%s\n", context_string_slice_to_cstring(string_as_slice(text)));

	StringSlice a, b;
	string_split(text, SLICE_FROM_STATIC_STRING("sit amet"), &a, &b);

	fprintf(stdout, "%.*s\n%.*s\n", STRING_FORMAT(a), STRING_FORMAT(b));

	String new = context_string_copy(text);
	fprintf(stdout, "Strings are Equal: %s.\n", string_slice_equal(string_slice(new, 0, 18), a) ? "true": "false");

	printf("hash\n");
	for (size_t current_slice_idx = 0; current_slice_idx < 128; current_slice_idx++)
	{
		size_t slice_length = 27;
		StringSlice current_slice = string_slice(text, (8 + current_slice_idx) % (STRING_LENGTH(text) - slice_length), slice_length);
		printf("%ju\n", (uintmax_t)string_slice_hash(current_slice));
	}

	String formatted_string = context_string_format(SLICE_FROM_STATIC_STRING("Hello, my name is %s\n"), SLICE_FROM_STATIC_STRING("John")); 
	printf("Result (str ptr: %p, length: %zu): %.*s", (void *)STRING_GET_RAW_POINTER(formatted_string), STRING_LENGTH(formatted_string), STRING_FORMAT(formatted_string));
	if (!string_slice_equal(string_as_slice(formatted_string), SLICE_FROM_STATIC_STRING("Hello, my name is John\n")))
	{
		fprintf(stderr, "Error: Formatted string did not match.\n");
		return -1;
	}

	String formatted_string_invalid = context_string_format(SLICE_FROM_STATIC_STRING("Hello, my name is %i\n"), SLICE_FROM_STATIC_STRING("Josh"));
	if (STRING_GET_RAW_POINTER(formatted_string_invalid) != NULL)
	{
		fprintf(stderr, "Error: Invalid string accepted.\n");
		return -1;
	}

	HashTable *table = hashtable_new(32, string_arena);
	if (table == NULL)
	{
		fprintf(stderr, "Error: could not allocate hash table.\n");
		return -1;
	}

	if (hashtable_update(table, SLICE_FROM_STATIC_STRING("cats"), 3) != 0)
	{
		fprintf(stderr, "Error: failed to allocate.\n");
		return -1;
	}
	if (hashtable_update(table, SLICE_FROM_STATIC_STRING("dogs"), 16) != 0)
	{
		fprintf(stderr, "Error: Failed to allocate.\n");
		return -1;
	}
	if (hashtable_update(table, SLICE_FROM_STATIC_STRING("horses"), 48) != 0)
	{
		fprintf(stderr, "Error: Failed to allocate.\n");
		return -1;
	}

	uint32_t cats = hashtable_get(table, SLICE_FROM_STATIC_STRING("cats"));
	uint32_t dogs = hashtable_get(table, SLICE_FROM_STATIC_STRING("dogs"));
	uint32_t horses = hashtable_get(table, SLICE_FROM_STATIC_STRING("horses"));
	printf("I have %i cats, %i dogs, and %i horses\n", cats, dogs, horses);

	Arena *arr_arena = arena_new(sizeof(int32_t) * 64);

	I32Array array = I32Array_new(32, 4, arr_arena);

	printf("Length: %zu\n", arraylen(array));
	for (size_t ii = 0; ii < 32; ii++)
	{
		if (I32Array_push(&array, ii) != 0)
		{
			fprintf(stderr, "Error: Could not push item\n");
			return -1;
		}
	}

	const size_t maxlen = arraylen(array);
	printf("Length: %zu\n", maxlen);

	for (size_t ii = 0; ii < maxlen; ii++)
	{
		int32_t item;
		if (I32Array_pop(&array, &item) != 0)
		{
			fprintf(stderr, "Error: Could not get item.\n");
			return -1;
		}
		printf("%i\n", item);
	}

	printf("Length: %zu\n", arraylen(array));

	uint64_t number = UINT64_MAX;
	StringSlice string_to_read = SLICE_FROM_STATIC_STRING("1234");
	if (string_slice_to_uint64(string_to_read, &number))
	{
		fprintf(stderr, "Error: Failed to parse uint64_t from string %.*s", STRING_FORMAT(string_to_read));
		return -1;
	}
	if (number != 1234)
	{
		fprintf(stderr, "Error: string %.*s was read as %llu, not 1234.\n", STRING_FORMAT(string_to_read), number);
		return -1;
	}


	arena_free(string_arena);
	string_arena = NULL;

}
