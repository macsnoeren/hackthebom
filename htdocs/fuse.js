// Burns the fuse at the top of the page down to where the reader is.
const fuse = document.querySelector('.fuse');
function burn() {
  const room = document.documentElement.scrollHeight - innerHeight;
  fuse.style.setProperty('--read', room > 0 ? Math.min(1, Math.max(0, scrollY / room)) : 0);
}
addEventListener('scroll', burn, { passive: true });
addEventListener('resize', burn);
burn();
