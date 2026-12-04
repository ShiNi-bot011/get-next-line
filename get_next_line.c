

#include "get_next_line.h"

ssize_t read_fill(int fd, char **buf, char **stash) {
  ssize_t bytes_read = 0;
  while (!ft_has_new_line(*stash, '\n')) {
    bytes_read = read(fd, *buf, BUFFER_SIZE);
    if (bytes_read <= 0) {
      return bytes_read;
    }
    (*buf)[bytes_read] = '\0';

    char *tmp;
    if (!*stash) {
      tmp = ft_strjoin("", *buf);
    } else {
      tmp = ft_strjoin(*stash, *buf);
    }
    if (!tmp) {
      clear_stash(stash, buf);
      return (-1);
    }
    free(*stash);
    *stash = tmp;
  }
  return bytes_read;
}

char *extract_line(const char *stash) {
  ssize_t size;
  if (ft_has_new_line(stash, '\n') == NULL) {
    size = ft_strlen(stash);
  } else {
    size = ft_has_new_line(stash, '\n') - stash + 1;
  }
  const char *temp = stash;
  char *line = malloc(sizeof(char) * (size + 1));
  if (!line)
    return (NULL);
  ssize_t i = 0;
  while (*temp && i < size) {
    line[i] = *temp;
    temp++;
    i++;
  }
  line[size] = '\0';
  return line;
} // 首先我要改到这个extractline可以一直extract直到完毕或者是遇到newline之前

void update_stash(char **stash, char **buf) {
  ssize_t size;
  if (ft_has_new_line(*stash, '\n')) {
    size = ft_strlen(*stash) - (ft_has_new_line(*stash, '\n') - *stash);
  } else {
    clear_stash(stash, buf);
    return;
  }
  char *tmp = malloc(sizeof(char) * (size));
  char *line = ft_has_new_line(*stash, '\n');
  line++;
  strcpy(tmp, line);
  free(*stash);
  *stash = tmp;

} // 然后我要改update stash, 如果没有newline直接
// cleanup那个stash如果有的话把stash update成下一个、n

char *get_next_line(int fd) {
  static char *stash;
  char *buffer;
  char *line;
  if (fd < 0 || BUFFER_SIZE <= 0) {
    return NULL;
  }
  buffer = (char *)malloc(BUFFER_SIZE + 1);
  if (!buffer) {
    return (NULL);
  }
  read_fill(fd, &buffer, &stash);
  if (!stash || !stash[0]) {
    clear_stash(&stash, &buffer);
    return NULL;
  }
  line = extract_line(stash);
  update_stash(&stash, &buffer);
  if (!line) {
    clear_stash(&stash, &buffer);
    return NULL;
  } else {
    clear_stash(NULL, &buffer);
  }

  return line;
  //
}
