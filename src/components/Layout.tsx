import { NavLink, Outlet } from "react-router-dom";
import { navLinks, siteConfig } from "../data/sample";

export function Layout() {
  return (
    <div className="shell">
      <div className="atmosphere" aria-hidden="true">
        <div className="haze haze-a" />
        <div className="haze haze-b" />
        <div className="scanlines" />
      </div>

      <header className="topbar">
        <NavLink to="/" className="brand-lockup" end>
          <span className="brand-mark" aria-hidden="true">
            <svg viewBox="0 0 40 40" fill="none">
              <path d="M6 30 L20 6 L34 30 Z" stroke="currentColor" strokeWidth="2.5" />
              <circle cx="20" cy="24" r="3.5" fill="currentColor" />
            </svg>
          </span>
          <span className="brand-text">
            <strong>{siteConfig.brand}</strong>
            <small>{siteConfig.brandSub}</small>
          </span>
        </NavLink>

        <nav className="nav" aria-label="Chính">
          {navLinks.map((link) => (
            <NavLink key={link.path} to={link.path} className={({ isActive }) => (isActive ? "active" : "")}>
              {link.label}
            </NavLink>
          ))}
        </nav>

        <a className="btn-discord" href={siteConfig.discordUrl} target="_blank" rel="noreferrer">
          Discord
        </a>
      </header>

      <main className="page-root">
        <Outlet />
      </main>

      <footer className="site-footer">
        <p>
          {siteConfig.brand} {siteConfig.brandSub} · {siteConfig.year} · Dữ liệu mẫu cho template
        </p>
      </footer>
    </div>
  );
}
