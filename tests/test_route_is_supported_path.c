#include "test.h"


void test_impl(void)
{
  struct HSRoute       *route   = hs_route_new();
  struct HSHttpRequest *request = hs_types_http_request_new();

  assert_true(!hs_route_is_supported_path(route, request));

  route->path = "/";
  assert_true(!hs_route_is_supported_path(route, request));

  route->path       = NULL;
  request->resource = "/";
  assert_true(hs_route_is_supported_path(route, request));

  route->path = "/";
  assert_true(hs_route_is_supported_path(route, request));

  route->path       = "/test/test/";
  request->resource = "/test/test/";
  assert_true(hs_route_is_supported_path(route, request));

  route->path       = "/test/test/";
  request->resource = "/test/test/test/";
  assert_true(!hs_route_is_supported_path(route, request));

  route->is_parent_path = true;
  assert_true(hs_route_is_supported_path(route, request));

  route->is_parent_path = false;
  route->path           = "/test1/test/";
  request->resource     = "/test2/test/";

  assert_true(!hs_route_is_supported_path(route, request));

  route->is_parent_path = true;
  route->path           = "";
  request->resource     = "/test2/test/";
  assert_true(!hs_route_is_supported_path(route, request));

  route->is_parent_path = true;
  route->path           = "test2/test/";
  request->resource     = "test2/test/";
  assert_true(!hs_route_is_supported_path(route, request));

  route->is_parent_path = false;
  route->path           = "/test2/test/index.html";
  request->resource     = "/test2/test/index.html";
  assert_true(hs_route_is_supported_path(route, request));

  route->is_parent_path = true;
  route->path           = "/test2/test/index.html";
  request->resource     = "/test2/test/index.html";
  assert_true(hs_route_is_supported_path(route, request));

  route->is_parent_path = true;
  route->path           = "/test2/test/index.html/";
  request->resource     = "/test2/test/index.html/abc";
  assert_true(hs_route_is_supported_path(route, request));

  route->is_parent_path = true;
  route->path           = "/test2/test/index.html";
  request->resource     = "/test2/test/index.html/abc";
  assert_true(hs_route_is_supported_path(route, request));

  route->path       = NULL;
  request->resource = NULL;
  hs_route_release_route(route);
  hs_types_http_request_release(request);
} /* test_impl */


int main(void)
{
  test_run(test_impl);
}

