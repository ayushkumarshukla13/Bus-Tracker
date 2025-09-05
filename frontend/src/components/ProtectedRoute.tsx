import { useAuth } from "@/context/AuthContext";
import { useNavigate } from "react-router-dom";
import { useEffect } from "react";

interface ProtectedRouteProps {
  children: React.ReactNode;
}

export const ProtectedRoute: React.FC<ProtectedRouteProps> = ({ children }) => {
  const { isAuthenticated, user } = useAuth();
  const navigate = useNavigate();

  useEffect(() => {
    console.log("ProtectedRoute - isAuthenticated:", isAuthenticated, "user:", user);
    if (!isAuthenticated || !user) {
      alert("Please login to access this page");
      navigate("/login");
    }
  }, [isAuthenticated, user, navigate]);

  // Double check authentication
  if (!isAuthenticated || !user) {
    return null;
  }

  return <>{children}</>;
};
