

# include <stdlib.h>
# include <unistd.h>
#include <stdio.h>
#  define BUFFER_SIZE 42
#include <fcntl.h>
#include <string.h>
void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;
	size_t				i;

	if (!dst && !src)
		return (NULL);
	d = (unsigned char *)dst;
	s = (const unsigned char *)src;
	i = 0;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (dst);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;

	while (s[i] != '\0')
	{
		i++;
	}
	return (i);


}

char	*ft_has_new_line(const char *s, int c)
{
	if(s) {
		while (*s != (char)c)
		{
			if (*s == '\0')
				return (NULL);
			s++;
		}
		return ((char *)s);
	}
	else {
		return NULL;
	}
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*str;
	size_t	len1;
	size_t	len2;

	if (!s1 || !s2)
		return (NULL);
	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	str = (char *)malloc(sizeof(char) * (len1 + len2 + 1));
	if (!str)
		return (NULL);
	ft_memcpy(str, s1, len1);
	ft_memcpy(str + len1, s2, len2);
	str[len1 + len2] = '\0';
	return (str);
}


char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*word;
	size_t	slen;

	if (!s)
		return (NULL);
	slen = ft_strlen(s);
	if (start >= slen)
	{
		word = (char *)malloc(1);
		if (!word)
			return (NULL);
		word[0] = '\0';
		return (word);
	}
	if (len > slen - start)
		len = slen - start;
	word = (char *)malloc(sizeof(char) * (len + 1));
	if (!word)
		return (NULL);
	ft_memcpy(word, s + start, len);
	word[len] = '\0';
	return (word);
}

void	clear_stash(char **stash)
{
	free(*stash);
	*stash=NULL;

}

ssize_t	read_fill(int fd, char **stash)
{
	char    *buf;
	ssize_t bytes_read;
	buf = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buf)
		return (-1);
	bytes_read = read(fd, buf, BUFFER_SIZE);
	if(bytes_read <= 0)
	{
		free(buf);
		return bytes_read;
	}
	buf[bytes_read] = '\0';

	ssize_t total_length =ft_strlen(*stash) + bytes_read + 1;
	char *tmp = malloc(sizeof(char) * (total_length));
	if (!tmp)
		return (-1);
	tmp = ft_strjoin(*stash, buf);
	if (!tmp) return (-1);
	free(*stash);
	*stash = tmp;
	return bytes_read;
}

char	*extract_line(const char *stash)
{/*	ssize_t size;
	if(ft_has_new_line(stash, '\n')==NULL) {
		size= ft_strlen(stash);
	}
	else {
		size = ft_has_new_line(stash, '\n')-stash +1;
	}

	char *line = malloc(sizeof(char) * (size));
	if (!line)
		return (NULL);
	line =ft_substr(stash, 0, size);
	if(!line) {
		return NULL;   //why need this
	}
	return line; */
	
}

void	update_stash(char **stash)
{	ssize_t size ;
	if(ft_has_new_line(*stash, '\n')) {
		size = ft_strlen(*stash)-(ft_has_new_line(*stash, '\n')-*stash);
	}
	else {
		clear_stash(stash);
		return;
	}
	char *tmp = malloc(sizeof(char) * (size));
	char * line=ft_has_new_line(*stash, '\n');
	line++;
	strcpy(tmp,line);
	free(*stash);
	*stash= tmp;

}

char*   get_next_line (int fd)
{
	static char* stash ;
	ssize_t bytes_read;
	stash = malloc(1);
	if (!stash)
		return (NULL);
	stash[0] = '\0';
	bytes_read=1;

}

char	*get_next_line(int fd)
{
	static char* stash ;
	ssize_t bytes_read;
	if (!stash &&bytes_read>0) {
		stash = malloc(1);
		if (!stash)
			return (NULL);
		stash[0] = '\0';
		bytes_read=1;
	}
	char* line;
	if (fd <0 || BUFFER_SIZE <=0) {
		return NULL;
	}

	while(!ft_has_new_line(stash, '\n') &&bytes_read >0) {
		ssize_t bytes_read=read_fill(fd, &stash);
	}
	if(bytes_read<0 || !stash || stash[0]=='\0') {
		clear_stash( &stash);
		return NULL;
	}
	line=extract_line(stash);
	if(!line) {
		clear_stash(&stash);
		return NULL;
	}
	update_stash( &stash);
	return line;

}

static void	run_test(const char *label, const char *str)
{
	int		fd[2];
	char	*line;

	printf("=== %s ===\n", label);
	if (pipe(fd) < 0)
		return ;
	write(fd[1], str, strlen(str));
	close(fd[1]);
	while ((line = get_next_line(fd[0])) != NULL)
	{
		printf("[%s]", line);
		free(line);
	}
	close(fd[0]);
	printf("\n\n");
}

int	main(void)
{
	run_test("Empty", "");
	run_test("Single \\n", "\n");
	run_test("Multiple \\n", "\n\n\n");
	run_test("1 line with \\n", "hello\n");
	run_test("1 line no \\n", "hello");
	run_test("Multi-line with \\n", "line 1\nline 2\nline 3\n");
	run_test("Multi-line no \\n", "line 1\nline 2\nline 3");
	printf("=== Invalid fd ===\n%p\n", (void *)get_next_line(-1));
	return (0);
}