// Minimal static server: / -> web/index.html as a normal firmware serves it, /?sim -> as the simulation firmware
// serves it (tools/web_variant.py), /serial-config.html -> tools/serial-config.html.
const http = require('http'), fs = require('fs'), path = require('path');
const { pageHtml } = require('./mock/page');
const tools = path.resolve(__dirname, '../tools');
http.createServer((req, res) => {
  const [url, query = ''] = req.url.split('?');
  if (url === '/') {
    try {
      const html = pageHtml(query.split('&').includes('sim'));
      res.writeHead(200, { 'Content-Type': 'text/html' });
      return res.end(html);
    } catch (e) { res.writeHead(500); return res.end(String(e.message)); }
  }
  const file = url === '/serial-config.html' ? path.join(tools, 'serial-config.html') : null;
  if (!file || !fs.existsSync(file)) { res.writeHead(404); return res.end(); }
  res.writeHead(200, { 'Content-Type': 'text/html' });
  fs.createReadStream(file).pipe(res);
}).listen(4173, '127.0.0.1');
