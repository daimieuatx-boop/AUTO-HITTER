import { useMemo, useState } from "react";
import type { Bank } from "../types";

interface BankSelectProps {
  banks: Bank[];
  value: string;
  onChange: (bin: string) => void;
  loading?: boolean;
}

export function BankSelect({ banks, value, onChange, loading }: BankSelectProps) {
  const [open, setOpen] = useState(false);
  const [search, setSearch] = useState("");

  const selected = banks.find((b) => b.bin === value);

  const filtered = useMemo(() => {
    const q = search.trim().toLowerCase();
    if (!q) return banks;
    return banks.filter(
      (b) =>
        b.name.toLowerCase().includes(q) ||
        b.shortName.toLowerCase().includes(q) ||
        b.code.toLowerCase().includes(q) ||
        b.bin.includes(q),
    );
  }, [banks, search]);

  return (
    <div className="field">
      <label htmlFor="bank-trigger">Ngân hàng</label>
      <div className="bank-select">
        <button
          id="bank-trigger"
          type="button"
          className={`bank-trigger ${open ? "open" : ""}`}
          onClick={() => setOpen((v) => !v)}
          disabled={loading}
        >
          {loading ? (
            <span className="bank-placeholder">Đang tải ngân hàng...</span>
          ) : selected ? (
            <>
              <img src={selected.logo} alt="" className="bank-logo" />
              <span className="bank-label">
                <strong>{selected.shortName}</strong>
                <small>{selected.name}</small>
              </span>
            </>
          ) : (
            <span className="bank-placeholder">Chọn ngân hàng</span>
          )}
          <svg className="chevron" viewBox="0 0 20 20" fill="currentColor">
            <path
              fillRule="evenodd"
              d="M5.23 7.21a.75.75 0 011.06.02L10 11.168l3.71-3.938a.75.75 0 111.08 1.04l-4.25 4.5a.75.75 0 01-1.08 0l-4.25-4.5a.75.75 0 01.02-1.06z"
              clipRule="evenodd"
            />
          </svg>
        </button>

        {open && (
          <div className="bank-dropdown">
            <input
              type="search"
              className="bank-search"
              placeholder="Tìm ngân hàng..."
              value={search}
              onChange={(e) => setSearch(e.target.value)}
              autoFocus
            />
            <ul className="bank-list">
              {filtered.length === 0 ? (
                <li className="bank-empty">Không tìm thấy ngân hàng</li>
              ) : (
                filtered.map((bank) => (
                  <li key={bank.bin}>
                    <button
                      type="button"
                      className={`bank-option ${bank.bin === value ? "selected" : ""}`}
                      onClick={() => {
                        onChange(bank.bin);
                        setOpen(false);
                        setSearch("");
                      }}
                    >
                      <img src={bank.logo} alt="" className="bank-logo" />
                      <span className="bank-label">
                        <strong>{bank.shortName}</strong>
                        <small>{bank.name}</small>
                      </span>
                    </button>
                  </li>
                ))
              )}
            </ul>
          </div>
        )}
      </div>
    </div>
  );
}
