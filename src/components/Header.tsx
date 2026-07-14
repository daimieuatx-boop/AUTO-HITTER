export function Header() {
  return (
    <header className="header">
      <div className="header-brand">
        <div className="logo">
          <svg viewBox="0 0 32 32" fill="none">
            <rect width="32" height="32" rx="8" fill="url(#logoGrad)" />
            <rect x="6" y="6" width="7" height="7" rx="1.5" fill="white" />
            <rect x="19" y="6" width="7" height="7" rx="1.5" fill="white" />
            <rect x="6" y="19" width="7" height="7" rx="1.5" fill="white" />
            <rect x="14" y="14" width="4" height="4" rx="1" fill="white" />
            <defs>
              <linearGradient id="logoGrad" x1="0" y1="0" x2="32" y2="32">
                <stop stopColor="#818cf8" />
                <stop offset="1" stopColor="#f472b6" />
              </linearGradient>
            </defs>
          </svg>
        </div>
        <div>
          <h1>VietQR Generator</h1>
          <p>Tạo mã QR chuyển khoản ngân hàng miễn phí</p>
        </div>
      </div>

      <div className="header-badge">
        <span className="pulse-dot" />
        Chuẩn NAPAS · VietQR
      </div>
    </header>
  );
}
