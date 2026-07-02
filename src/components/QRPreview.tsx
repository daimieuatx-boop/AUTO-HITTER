import { useEffect, useState } from "react";
import type { Bank } from "../types";
import { formatCurrency } from "../utils/format";

interface QRPreviewProps {
  bank?: Bank;
  accountNumber: string;
  accountName: string;
  amount: string;
  content: string;
  qrUrl: string | null;
  isReady: boolean;
}

export function QRPreview({
  bank,
  accountNumber,
  accountName,
  amount,
  content,
  qrUrl,
  isReady,
}: QRPreviewProps) {
  const [copied, setCopied] = useState(false);
  const [imgLoaded, setImgLoaded] = useState(false);

  useEffect(() => {
    setImgLoaded(false);
  }, [qrUrl]);

  async function handleCopy() {
    if (!qrUrl) return;
    try {
      await navigator.clipboard.writeText(qrUrl);
      setCopied(true);
      setTimeout(() => setCopied(false), 2000);
    } catch {
      /* ignore */
    }
  }

  async function handleDownload() {
    if (!qrUrl) return;
    try {
      const res = await fetch(qrUrl);
      const blob = await res.blob();
      const url = URL.createObjectURL(blob);
      const a = document.createElement("a");
      a.href = url;
      a.download = `vietqr-${accountNumber || "qr"}.png`;
      a.click();
      URL.revokeObjectURL(url);
    } catch {
      window.open(qrUrl, "_blank");
    }
  }

  return (
    <section className="panel preview-panel">
      <div className="panel-header">
        <div className="panel-icon preview-icon">
          <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2">
            <rect x="3" y="3" width="7" height="7" rx="1" />
            <rect x="14" y="3" width="7" height="7" rx="1" />
            <rect x="3" y="14" width="7" height="7" rx="1" />
            <rect x="14" y="14" width="3" height="3" />
            <rect x="18" y="14" width="3" height="3" />
            <rect x="14" y="18" width="3" height="3" />
            <rect x="18" y="18" width="3" height="3" />
          </svg>
        </div>
        <div>
          <h2>Xem trước QR</h2>
          <p>Mã QR cập nhật theo thời gian thực</p>
        </div>
      </div>

      <div className="panel-body preview-body">
        <div className={`qr-frame ${isReady ? "ready" : ""}`}>
          {!isReady ? (
            <div className="qr-placeholder">
              <div className="qr-placeholder-icon">
                <svg viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="1.5">
                  <rect x="3" y="3" width="7" height="7" rx="1" />
                  <rect x="14" y="3" width="7" height="7" rx="1" />
                  <rect x="3" y="14" width="7" height="7" rx="1" />
                  <path d="M14 14h3v3h-3zM18 14h3v3h-3zM14 18h3v3h-3zM18 18h3v3h-3z" />
                </svg>
              </div>
              <p>QR sẽ hiển thị ở đây sau khi nhập đủ</p>
              <strong>Ngân hàng + Số tài khoản</strong>
            </div>
          ) : (
            <>
              {!imgLoaded && <div className="qr-skeleton" />}
              <img
                src={qrUrl!}
                alt="Mã QR VietQR"
                className={`qr-image ${imgLoaded ? "visible" : ""}`}
                onLoad={() => setImgLoaded(true)}
                onError={() => setImgLoaded(true)}
              />
            </>
          )}
        </div>

        {isReady && (
          <div className="qr-actions">
            <button type="button" className="btn btn-primary" onClick={handleDownload}>
              <svg viewBox="0 0 20 20" fill="currentColor">
                <path d="M10.75 2.75a.75.75 0 00-1.5 0v8.614L6.295 8.235a.75.75 0 10-1.09 1.03l4.25 4.5a.75.75 0 001.09 0l4.25-4.5a.75.75 0 00-1.09-1.03l-2.955 3.129V2.75z" />
                <path d="M3.5 12.75a.75.75 0 00-1.5 0v2.5A2.75 2.75 0 004.75 18h10.5A2.75 2.75 0 0018 15.25v-2.5a.75.75 0 00-1.5 0v2.5c0 .69-.56 1.25-1.25 1.25H4.75c-.69 0-1.25-.56-1.25-1.25v-2.5z" />
              </svg>
              Tải xuống QR
            </button>
            <button type="button" className="btn btn-secondary" onClick={handleCopy}>
              <svg viewBox="0 0 20 20" fill="currentColor">
                <path d="M7 3.5A1.5 1.5 0 018.5 2h3.879a1.5 1.5 0 011.06.44l3.122 3.12A1.5 1.5 0 0117 6.622V12.5a1.5 1.5 0 01-1.5 1.5h-1v-3.879a1.5 1.5 0 00-.44-1.06L11.378 6.44A1.5 1.5 0 0010.318 6H7v-2.5z" />
                <path d="M4.5 8A1.5 1.5 0 003 9.5v6A1.5 1.5 0 004.5 17h7a1.5 1.5 0 001.5-1.5v-6A1.5 1.5 0 0011.5 8h-7z" />
              </svg>
              {copied ? "Đã sao chép!" : "Sao chép link"}
            </button>
          </div>
        )}

        <dl className="summary-list">
          <div className="summary-row">
            <dt>Ngân hàng</dt>
            <dd className={bank ? "filled" : ""}>
              {bank ? (
                <span className="summary-bank">
                  <img src={bank.logo} alt="" />
                  {bank.shortName}
                </span>
              ) : (
                "—"
              )}
            </dd>
          </div>
          <div className="summary-row">
            <dt>Số tài khoản</dt>
            <dd className={accountNumber ? "filled" : ""}>{accountNumber || "—"}</dd>
          </div>
          <div className="summary-row">
            <dt>Tên người nhận</dt>
            <dd className={accountName ? "filled" : ""}>{accountName || "—"}</dd>
          </div>
          <div className="summary-row">
            <dt>Số tiền</dt>
            <dd className={amount ? "filled amount" : ""}>
              {amount ? `${formatCurrency(amount)} ₫` : "—"}
            </dd>
          </div>
          <div className="summary-row">
            <dt>Nội dung</dt>
            <dd className={content ? "filled" : ""}>{content || "—"}</dd>
          </div>
        </dl>
      </div>
    </section>
  );
}
