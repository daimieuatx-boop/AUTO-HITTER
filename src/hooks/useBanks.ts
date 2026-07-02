import { useEffect, useState } from "react";
import type { Bank } from "../types";

interface BanksResponse {
  code: string;
  data: Bank[];
}

export function useBanks() {
  const [banks, setBanks] = useState<Bank[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState<string | null>(null);

  useEffect(() => {
    let cancelled = false;

    async function fetchBanks() {
      try {
        const res = await fetch("https://api.vietqr.io/v2/banks");
        if (!res.ok) throw new Error("Không thể tải danh sách ngân hàng");
        const json: BanksResponse = await res.json();
        if (!cancelled) {
          setBanks(json.data.filter((b) => b.transferSupported === 1));
          setError(null);
        }
      } catch (err) {
        if (!cancelled) {
          setError(err instanceof Error ? err.message : "Lỗi không xác định");
        }
      } finally {
        if (!cancelled) setLoading(false);
      }
    }

    fetchBanks();
    return () => {
      cancelled = true;
    };
  }, []);

  return { banks, loading, error };
}
