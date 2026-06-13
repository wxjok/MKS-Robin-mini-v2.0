document.addEventListener('DOMContentLoaded', () => {
  const wsProto = location.protocol === 'https:' ? 'wss:' : 'ws:';
  const ws = new WebSocket(`${wsProto}//${location.host}/ws`);

  ws.onmessage = (e) => {
    if (typeof e.data === 'string') {
      let node = document.createElement('li');
      let text = document.createTextNode(e.data);
      node.appendChild(text);
      document.getElementById('serial-output').appendChild(node);
    }
  };

  const MAX_CMD_LENGTH = 96;

  document.getElementById('serial-command-form').addEventListener('submit', (e) => {
    e.preventDefault();

    let value = document.getElementById('serial-command').value.trim();

    if (!value || value.length > MAX_CMD_LENGTH) return;

    ws.send(`${value}\n`);

    document.getElementById('serial-command').value = '';
  });
});
