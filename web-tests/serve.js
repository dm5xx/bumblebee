// Minimal static server: / -> web/index.html, /serial-config.html -> tools/serial-config.html.
const http = require('http'), fs = require('fs'), path = require('path');
const web = path.resolve(__dirname, '../web'), tools = path.resolve(__dirname, '../tools');
http.createServer((req, res) => {
  const url = req.url.split('?')[0];
  const file = url === '/' ? path.join(web, 'index.html')
    : url === '/serial-config.html' ? path.join(tools, 'serial-config.html')
    : null;
  if (!file || !fs.existsSync(file)) { res.writeHead(404); return res.end(); }
  res.writeHead(200, { 'Content-Type': 'text/html' });
  fs.createReadStream(file).pipe(res);
}).listen(4173, '127.0.0.1');
