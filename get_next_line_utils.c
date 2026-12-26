# include "get_next_line.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t	i;

	i = 0;
	if (src == NULL && dest == NULL)
		return (dest);
	while (i < n)
	{
		((char *)dest)[i] = ((const char *)src)[i];
		i++;
	}
	return (dest);
}
void * free_all(char ** first, char ** second)
{
	if(first!=NULL && *first!=NULL)
	{
		free(*first);
		*first=NULL;
	}
	if(second!=NULL && *second!=NULL)
	{
		free(*second);
		*second=NULL;
	}
	return NULL;
}
void * free_one(char ** first)
{
	if(*first!=NULL)
		free(*first);
	*first=NULL;
	return NULL;
}

void *compact_malloc(char **c,size_t s)
{
	if(!c)
		return NULL;
	*c = malloc(sizeof(char)*s);
	if(!*c)
		return NULL;
	return *c;
}
size_t len(char *str){
	size_t char_amount;

	char_amount=0;
	if(str){
		while(*str)
		{
			str++;
			char_amount++;
		}
	}
	return char_amount;
}
// char * gnl (char * buffer, char * last_char_printed)
// {
//     char * end_at;
    
//     size_t i;
//     if(!buffer)
//         return (NULL);
    
//     while(buffer[i] != last_char_printed && i < BUFFER_SIZE)
//         i++;
//     end_at=buffer[i];
//     return  end_at;
// }
