#include "fsio.h"
#include "test.h"
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>


void test_impl(void)
{
  char *raw = "POST /testpost HTTP/1.0\r\n"
              "Host: MyHost\r\n"
              "Connection: close\r\n"
              "Content-Length: 13\r\n"
              "Content-Type: application/x-www-form-urlencoded\r\n"
              "\r\n"
              "12345\n67890\n\nDO NOT READ THIS";

  char *filename = "./test_types_http_request_payload_to_file.txt";

  fsio_write_text_file(filename, raw);

  int                         socket    = open(filename, O_RDONLY);
  struct HSSocket             *hssocket = hs_socket_plain_new(socket);
  struct HSHttpRequest        *request  = hs_parser_parse_request(hssocket);

  struct HSHttpRequestPayload *payload = request->payload;
  assert_true(payload != NULL);

  assert_true(!hs_types_http_request_payload_is_loaded(request));
  char *content = hs_types_http_request_payload_to_string(request);
  assert_true(hs_types_http_request_payload_is_loaded(request));
  assert_string_equal(content, "12345\n67890\n\n");
  hs_io_free(content);
  content = hs_types_http_request_payload_to_string(request);
  assert_true(content == NULL);

  hs_types_http_request_release(request);
  hs_socket_close_and_release(hssocket);
  fsio_remove(filename);
}


int main(void)
{
  test_run(test_impl);
}

