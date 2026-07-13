import { Route, Routes } from "react-router-dom";
import { Layout } from "./components/Layout";
import { HomePage } from "./pages/HomePage";
import { NewsPage } from "./pages/NewsPage";
import { EventsPage } from "./pages/EventsPage";
import { GuidesPage } from "./pages/GuidesPage";
import { RulesPage } from "./pages/RulesPage";
import { ResourcesPage } from "./pages/ResourcesPage";

export default function App() {
  return (
    <Routes>
      <Route element={<Layout />}>
        <Route path="/" element={<HomePage />} />
        <Route path="/tin-tuc" element={<NewsPage />} />
        <Route path="/su-kien" element={<EventsPage />} />
        <Route path="/huong-dan" element={<GuidesPage />} />
        <Route path="/noi-quy" element={<RulesPage />} />
        <Route path="/tai-nguyen" element={<ResourcesPage />} />
      </Route>
    </Routes>
  );
}
