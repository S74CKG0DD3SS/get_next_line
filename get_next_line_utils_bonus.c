#include "get_next_line_bonus.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	new_len;
	size_t	s_len;
	size_t	i;
	char	*new_s;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (start >= s_len)
		new_len = 0;
	else if (len > s_len - start)
		new_len = s_len - start;
	else
		new_len = len;
	new_s = malloc(new_len + 1);
	if (new_s == NULL)
		return (NULL);
	i = 0;
	while (i < new_len)
	{
		new_s[i] = s[start + i];
		i++;
	}
	new_s[i] = 0x00;
	return (new_s);
}

static void	fill_join(char *new, char const *s1, char const *s2)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (s1[i])
	{
		new[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
	{
		new[i + j] = s2[j];
		j++;
	}
	new[i + j] = 0x00;
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*new;
	size_t	s1_len;
	size_t	s2_len;

	if (!s1 || !s2)
		return (NULL);
	s1_len = ft_strlen(s1);
	s2_len = ft_strlen(s2);
	if (s2_len == SIZE_MAX || s1_len  > SIZE_MAX - s2_len - 1)
		return (NULL);
	new = malloc(s1_len + s2_len + 1);
	if (new == NULL)
		return (NULL);
	fill_join(new, s1, s2);
	return (new);
}

char	*ft_strchr(const char *s, int c)
{
	while (*s != (char)c && *s != '\0')
		s++;
	if (*s == (char)c)
		return ((char *)s);
	return (NULL);
}

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_strdup(const char *s)
{
	size_t	s_len;
	size_t	i;
	char	*new_s;

	s_len = ft_strlen(s);
	new_s = malloc(s_len + 1);
	if (new_s == NULL)
		return (NULL);
	i = 0;
	while (s[i])
	{
		new_s[i] = s[i];
		i++;
	}
	new_s[i] = 0x00;
	return (new_s);
}