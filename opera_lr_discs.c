#include "opera_lr_discs.h"

#include "file/file_path.h"
#include "retro_miscellaneous.h"
#include "streams/file_stream.h"
#include "string/stdstring.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static char     **g_DISCS       = NULL;
static unsigned   g_DISCS_COUNT = 0;

static
bool
discs_append(const char *path_)
{
  char **discs;

  discs = (char**)realloc(g_DISCS,(g_DISCS_COUNT + 1) * sizeof(*discs));
  if(discs == NULL)
    return false;

  g_DISCS = discs;
  g_DISCS[g_DISCS_COUNT] = NULL;
  if(path_ != NULL)
    {
      g_DISCS[g_DISCS_COUNT] = strdup(path_);
      if(g_DISCS[g_DISCS_COUNT] == NULL)
        return false;
    }
  g_DISCS_COUNT++;

  return true;
}

/* Cuts @line_ to the path it holds; NULL for an empty line or a comment. */
static
char*
playlist_line_path(char *line_)
{
  size_t len;

  string_trim_whitespace(line_);
  if((line_[0] == 0) || (line_[0] == '#'))
    return NULL;

  len = strlen(line_);
  if((len > 2) && (line_[0] == '"') && (line_[len - 1] == '"'))
    {
      line_[len - 1] = 0;
      line_++;
    }

  return line_;
}

static
bool
discs_read_playlist(const char *playlist_)
{
  char    *text;
  char    *line;
  char    *next;
  int64_t  size;

  text = NULL;
  size = 0;
  if(!filestream_read_file(playlist_,(void**)&text,&size) || (text == NULL))
    return false;

  for(line = text; line != NULL; line = next)
    {
      char *path;

      next = strchr(line,'\n');
      if(next != NULL)
        *next++ = 0;

      path = playlist_line_path(line);
      if(path != NULL)
        {
          char resolved[PATH_MAX_LENGTH];

          fill_pathname_resolve_relative(resolved,
                                         playlist_,
                                         path,
                                         sizeof(resolved));
          if(!discs_append(resolved))
            break;
        }
    }

  free(text);

  return (g_DISCS_COUNT > 0);
}

bool
opera_lr_discs_read(const char *path_)
{
  opera_lr_discs_clear();

  if(path_ == NULL)
    return false;

  if(string_is_equal_noncase(path_get_extension(path_),"m3u"))
    return discs_read_playlist(path_);

  return discs_append(path_);
}

void
opera_lr_discs_clear(void)
{
  unsigned i;

  for(i = 0; i < g_DISCS_COUNT; i++)
    free(g_DISCS[i]);
  free(g_DISCS);

  g_DISCS       = NULL;
  g_DISCS_COUNT = 0;
}

unsigned
opera_lr_discs_count(void)
{
  return g_DISCS_COUNT;
}

const char*
opera_lr_discs_path(unsigned index_)
{
  if(index_ >= g_DISCS_COUNT)
    return NULL;

  return g_DISCS[index_];
}

bool
opera_lr_discs_add(void)
{
  return discs_append(NULL);
}

bool
opera_lr_discs_replace(unsigned    index_,
                       const char *path_)
{
  char *path;

  if((index_ >= g_DISCS_COUNT) || (path_ == NULL))
    return false;

  path = strdup(path_);
  if(path == NULL)
    return false;

  free(g_DISCS[index_]);
  g_DISCS[index_] = path;

  return true;
}

bool
opera_lr_discs_remove(unsigned index_)
{
  if(index_ >= g_DISCS_COUNT)
    return false;

  free(g_DISCS[index_]);
  g_DISCS_COUNT--;
  memmove(&g_DISCS[index_],
          &g_DISCS[index_ + 1],
          (g_DISCS_COUNT - index_) * sizeof(*g_DISCS));

  return true;
}
