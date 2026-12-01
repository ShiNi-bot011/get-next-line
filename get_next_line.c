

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
	if(s) {
		size_t	i;

		i = 0;

		while (s[i] != '\0')
		{
			i++;
		}
		return (i);
	}
	else {
		return 0;
	}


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

void	clear_stash(char **stash,char** buffer)
{	if(stash &&*stash) {
		free(*stash);
		*stash=NULL;
	}
	if(buffer &&*buffer) {
		free(*buffer);
		*buffer=NULL;
	}

}

ssize_t	read_fill(int fd,char** buf, char **stash)
{	ssize_t bytes_read;
	while(!ft_has_new_line(*stash, '\n'))
	{
		bytes_read = read(fd, *buf, BUFFER_SIZE);
		if(bytes_read <= 0)
		{
			return bytes_read;
		}
		(*buf)[bytes_read] = '\0';

		ssize_t total_length =ft_strlen(*stash) + bytes_read + 1;
		char *tmp = malloc(sizeof(char) * (total_length));
		if (!tmp)
		{
			clear_stash(stash,buf);
			return (-1);

		}
		if(!*stash) {
			tmp=*buf;
		}
		else {
			tmp = ft_strjoin(*stash, *buf);
		}
		if (!tmp) {
			clear_stash(stash,buf);
			return (-1);
		}
		free(*stash);
		*stash = tmp;
	}
	return bytes_read;
}

char	*extract_line(const char *stash)
{	/*	ssize_t size;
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
	ssize_t size;
	if(ft_has_new_line(stash, '\n')==NULL) {
		size= ft_strlen(stash);
	}
	else {
		size = ft_has_new_line(stash, '\n')-stash +1;
	}
	const char* temp=stash;
	char *line = malloc(sizeof(char) * (size));
	ssize_t i=0;
	while (*temp && i<size) {
		line[i]=*temp;
		temp++;
		i++;
	}
	return line;
}// 首先我要改到这个extractline可以一直extract直到完毕或者是遇到newline之前

void	update_stash(char **stash,char** buf)
{	ssize_t size ;
	if(ft_has_new_line(*stash, '\n')) {
		size = ft_strlen(*stash)-(ft_has_new_line(*stash, '\n')-*stash);
	}
	else {
		clear_stash(stash,buf);
		return;
	}
	char *tmp = malloc(sizeof(char) * (size));
	char * line=ft_has_new_line(*stash, '\n');
	line++;
	strcpy(tmp,line);
	free(*stash);
	*stash= tmp;


} //然后我要改update stash, 如果没有newline直接
//cleanup那个stash如果有的话把stash update成下一个、n


char	*get_next_line(int fd)
{
	static char* stash ;
	char* buffer;
	char* line;
	if (fd <0 || BUFFER_SIZE <=0) {
		return NULL;
	}
	buffer =(char*)malloc(BUFFER_SIZE+1);
	if (!buffer) {
		return (NULL);
	}
	 read_fill(fd, &buffer,&stash);
	if(!stash) {
		clear_stash(&stash,&buffer);
		return NULL;
	}
	line=extract_line(stash);
	update_stash( &stash,&buffer);
	return line;
	//
}


int	main(void)
{
	int		fd[2];
	char	*line;

	if (pipe(fd) < 0)
		return (1);
	write(fd[1], "line 1\nline 2\nline 3", 20);
	close(fd[1]);
	while ((line = get_next_line(fd[0])) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd[0]);
	return (0);
}
