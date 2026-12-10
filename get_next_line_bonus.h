#ifndef GET_NEXT_LINE_BONUS_H
#define GET_NEXT_LINE_BONUS_H

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 42
#endif

#ifndef MAX_FD
#define MAX_FD 1024
#endif

char	*get_next_line(int fd);

int		read_to_remainder(int fd, char **remainder);
int		append(char **remainder, char *buffer);
char	*extract_line(char *remainder);
int		update_remainder(char **remainder);

char	*ft_substr(char const *s, unsigned int start, size_t len);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strchr(const char *s, int c);
size_t	ft_strlen(const char *str);
char	*ft_strdup(const char *s);

#endif

