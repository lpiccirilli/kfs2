#include "../include/lib.h"

void	memset(void *str, int c, size_t n)
{
	size_t	i;
	char	*temp;

	temp = (char *)str;
	i = 0;
	while (i < n)
		temp[i++] = (unsigned char)c;
	return ;
}
