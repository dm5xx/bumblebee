#include "web/JsonRoutes.h"

namespace bumblebxx {

namespace {

// 32 rules with two 100 character URLs and 20 placeholders serialize to roughly 13 KB. Must stay below the
// largest request the server takes (HttpServer::kMaxRequestBytes), or the 413 below is never reached.
constexpr size_t kMaxJsonBody = 15 * 1024;

}  // namespace

void JsonRoutes::post(const char* path, JsonHandler handler) {
  server_.on("POST", path, [handler](HttpRequest& request) {
    const mg_str body = request.body();
    if (body.len > kMaxJsonBody) {
      request.sendError("Request too large", 413);
      return;
    }
    JsonDocument doc;
    if (body.len > 0 && deserializeJson(doc, body.buf, body.len)) {
      request.sendError("Invalid JSON");
      return;
    }
    handler(request, doc.as<JsonVariantConst>());
  });
}

}  // namespace bumblebxx
