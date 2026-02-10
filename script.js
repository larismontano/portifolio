/* botão tema claro e escuro  */
(function () {
  const botaoTema = document.getElementById('temaBtn');
  if (!botaoTema) return;

  const temaSalvo = localStorage.getItem('tema');
  if (temaSalvo === 'escuro') {
    document.body.classList.add('dark');
    botaoTema.textContent = '☀️';
  } else {
    botaoTema.textContent = '🌙';
  }

  botaoTema.addEventListener('click', () => {
    document.body.classList.toggle('dark');
    const escuroAtivo = document.body.classList.contains('dark');
    botaoTema.textContent = escuroAtivo ? '☀️' : '🌙';
    localStorage.setItem('tema', escuroAtivo ? 'escuro' : 'claro');
  });
})();

/* bom dia de acordo com o horário */
(function () {
  const el = document.getElementById('saudacao');
  if (!el) return;

  const h = new Date().getHours();
  el.textContent =
    h < 12 ? '☀️ Bom dia, visitante!' :
    h < 18 ? '🌤️ Boa tarde, visitante!' :
             '🌙 Boa noite, visitante!';
})();

/* menu hamburguer */
(function () {
  const btn = document.getElementById('menuBtn');
  const menu = document.getElementById('menu');
  const fechar = document.getElementById('fecharMenu');
  const backdrop = document.getElementById('backdrop');

  if (!btn || !menu) return;

  /* abrir menu lateral */
  function abrirMenu() {
    menu.classList.add('show');
    menu.setAttribute('aria-hidden', 'false');

    if (backdrop) {
      backdrop.hidden = false;
      requestAnimationFrame(() => backdrop.classList.add('show'));
    }

    document.body.style.overflow = 'hidden';
  }

  /* fechar menu lateral */
  function fecharMenuFn() {
    menu.classList.remove('show');
    menu.setAttribute('aria-hidden', 'true');

    if (backdrop) {
      backdrop.classList.remove('show');
      setTimeout(() => (backdrop.hidden = true), 200);
    }

    document.body.style.overflow = '';
  }

  btn.addEventListener('click', abrirMenu);
  if (fechar) fechar.addEventListener('click', fecharMenuFn);
  if (backdrop) backdrop.addEventListener('click', fecharMenuFn);

  // fecha ao clicar em algum link do menu
  menu.querySelectorAll('a').forEach(a =>
    a.addEventListener('click', fecharMenuFn)
  );

  // ESC fecha o menu
  document.addEventListener('keydown', (e) => {
    if (e.key === 'Escape' && menu.classList.contains('show')) {
      fecharMenuFn();
    }
  });
})();

/* validação do formulário */
(function () {
  const form = document.getElementById('form-contato');
  if (!form) return;

  const nome = document.getElementById('nome');
  const email = document.getElementById('email');
  const mensagem = document.getElementById('mensagem');
  const sucesso = document.getElementById('sucesso');

  // helpers
  const setErro = (input, msg) => {
    const small = input?.nextElementSibling;
    if (small && small.tagName.toLowerCase() === 'small') {
      small.textContent = msg || '';
    }
    input?.classList.add('is-invalid');
  };

  const limparErro = (input) => {
    const small = input?.nextElementSibling;
    if (small && small.tagName.toLowerCase() === 'small') {
      small.textContent = '';
    }
    input?.classList.remove('is-invalid');
  };

  const emailValido = (valor) => {
    // validação simples de e-mail
    return /^[^\s@]+@[^\s@]+\.[^\s@]+$/.test(valor);
  };

  /* validação em tempo real */
  [nome, email, mensagem].forEach((el) => {
    if (!el) return;

    el.addEventListener('input', () => limparErro(el));

    el.addEventListener('blur', () => {
      if (el === nome && (!nome.value || nome.value.trim().length < 2)) {
        setErro(nome, 'Informe seu nome (mín. 2 caracteres).');
      }
      if (el === email && !emailValido(email.value.trim())) {
        setErro(email, 'Digite um e-mail válido (ex: nome@dominio.com).');
      }
      if (el === mensagem && (!mensagem.value || mensagem.value.trim().length < 5)) {
        setErro(mensagem, 'Escreva uma mensagem (mín. 5 caracteres).');
      }
    });
  });

  // submit
  form.addEventListener('submit', (e) => {
    e.preventDefault();
    let ok = true;

    // Nome
    if (!nome.value || nome.value.trim().length < 2) {
      setErro(nome, 'Informe seu nome (mín. 2 caracteres).');
      ok = false;
    } else {
      limparErro(nome);
    }

    // Email
    const vEmail = email.value.trim();
    if (!vEmail || !emailValido(vEmail)) {
      setErro(email, 'Digite um e-mail válido (ex: nome@dominio.com).');
      ok = false;
    } else {
      limparErro(email);
    }

    // Mensagem
    if (!mensagem.value || mensagem.value.trim().length < 5) {
      setErro(mensagem, 'Escreva uma mensagem (mín. 5 caracteres).');
      ok = false;
    } else {
      limparErro(mensagem);
    }

    if (!ok) {
      const primeiroErro = form.querySelector('.is-invalid');
      if (primeiroErro) primeiroErro.focus();
      if (sucesso) sucesso.style.display = 'none';
      return;
    }

    // Se chegou aqui, está válido
    form.reset();
    [nome, email, mensagem].forEach(limparErro);

    if (sucesso) {
      sucesso.style.display = 'block';
      setTimeout(() => (sucesso.style.display = 'none'), 4000);
    }
  });
})();

/* relógio digital */
(function () {
  const relogio = document.getElementById('relogio');
  if (!relogio) return;

  function atualizarRelogio() {
    const agora = new Date();
    const horas = agora.getHours().toString().padStart(2, '0');
    const minutos = agora.getMinutes().toString().padStart(2, '0');
    const segundos = agora.getSeconds().toString().padStart(2, '0');
    relogio.textContent = `${horas}:${minutos}:${segundos}`;
  }

  atualizarRelogio();
  setInterval(atualizarRelogio, 1000);
})();
