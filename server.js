const http = require("http");
const url = require("url");

let count = 0;

const server = http.createServer((req, res) => {
  const parsedUrl = url.parse(req.url, true);
  const pathname = parsedUrl.pathname;

  res.setHeader("Content-Type", "text/plain");

  if (pathname === "/count") {
    res.statusCode = 200;
    res.end(count.toString());
  } else if (pathname === "/trigger") {
    count = count + 1;
    res.statusCode = 200;
    res.end("ok, " + count.toString());
  } else if (pathname === "/reset") {
    count = 0;
    res.statusCode = 200;
    res.end("ok, " + count.toString());
  } else {
    res.statusCode = 404;
    res.end("Not Found");
  }
});

const PORT = 28080;
server.listen(PORT, "0.0.0.0", () => {
  console.log(`Server running at http://0.0.0.0:${PORT}/`);
});
