import { featuredStats, newsItems, siteConfig } from "../data/sample";

export function HomePage() {
  return (
    <div className="home">
      <section className="hero">
        <div className="hero-media" aria-hidden="true">
          <div className="city-glow" />
          <div className="hero-grid" />
        </div>

        <div className="hero-content">
          <p className="hero-kicker">{siteConfig.tagline}</p>
          <h1 className="hero-brand">
            <span className="ghost" aria-hidden="true">
              {siteConfig.brand}
            </span>
            <span className="solid">{siteConfig.brand}</span>
            <span className="sub">{siteConfig.brandSub}</span>
          </h1>
          <p className="hero-year">[{siteConfig.year}]</p>
          <p className="hero-support">
            Thành phố nhập vai mở 24/7 — whitelist, nghề nghiệp tùy biến, kinh tế sống động.
          </p>

          <div className="hero-cta">
            <a className="btn btn-primary" href={siteConfig.connectUrl}>
              Vào server
            </a>
            <a className="btn btn-ghost" href={siteConfig.discordUrl} target="_blank" rel="noreferrer">
              Đăng ký whitelist
            </a>
          </div>
        </div>

        <aside className="hero-meta">
          <div className="meta-block">
            <span className="meta-label">Trạng thái</span>
            <span className={`meta-value status-${siteConfig.status}`}>
              <i className="pulse" />
              Online · {siteConfig.players.online}/{siteConfig.players.max}
            </span>
          </div>
          <div className="meta-block">
            <span className="meta-label">Lượt truy cập</span>
            <span className="meta-value mono">{siteConfig.visits.toLocaleString("vi-VN")}</span>
          </div>
          <div className="meta-block">
            <span className="meta-label">Lượt đăng ký</span>
            <span className="meta-value mono">{siteConfig.registrations.toLocaleString("vi-VN")}</span>
          </div>
        </aside>
      </section>

      <section className="feature-strip">
        {featuredStats.map((item) => (
          <div key={item.key} className="feature-item">
            <span className="feature-key">
              {item.key}
              <em>_</em>
            </span>
            <strong>{item.value}</strong>
          </div>
        ))}
      </section>

      <section className="home-news">
        <div className="section-head">
          <h2>Tin mới</h2>
          <p>Cập nhật gần nhất từ thành phố (dữ liệu mẫu)</p>
        </div>
        <ul className="news-rail">
          {newsItems.slice(0, 3).map((item) => (
            <li key={item.id}>
              <article>
                <span className="tag">{item.category}</span>
                <time dateTime={item.date}>{item.date}</time>
                <h3>{item.title}</h3>
                <p>{item.excerpt}</p>
              </article>
            </li>
          ))}
        </ul>
      </section>
    </div>
  );
}
