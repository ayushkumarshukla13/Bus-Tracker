import { Button } from "@/components/ui/button";
import {
  Card,
  CardContent,
  CardDescription,
  CardFooter,
  CardHeader,
  CardTitle,
} from "@/components/ui/card";
import { Input } from "@/components/ui/input";
import { Label } from "@/components/ui/label";
import { Bus } from "lucide-react";
import { useState } from "react";
import { useNavigate } from "react-router-dom";

export default function Sign() {
  const navigate = useNavigate();
  const [formData, setFormData] = useState({
    name: "",
    email: "",
    password: ""
  });

  const handleInputChange = (e: React.ChangeEvent<HTMLInputElement>) => {
    const { id, value } = e.target;
    setFormData(prev => ({
      ...prev,
      [id]: value
    }));
  };

  const handleSignUp = async (e: React.FormEvent) => {
    e.preventDefault();
    
    // Basic validation
    if (!formData.name || !formData.email || !formData.password) {
      alert("Please fill in all fields");
      return;
    }

    try {
      const response = await fetch("http://localhost:3000/api/user/register", {
        method: "POST",
        headers: {
          "Content-Type": "application/json",
        },
        body: JSON.stringify(formData),
      });

      const data = await response.json();

      if (data.success) {
        alert("Account created successfully!");
        navigate("/login");
      } else {
        alert(data.message || "Failed to create account");
      }
    } catch (error) {
      console.error("Signup error:", error);
      alert("Failed to create account. Please try again.");
    }
  };
  return (
    <div className="min-h-screen bg-gray-100 flex items-center justify-center p-6">
      <Card className="w-full max-w-lg bg-white p-10 rounded-lg shadow-md transition-shadow hover:shadow-lg">
        <CardHeader className="space-y-3">
          <div className="flex items-center justify-center mb-6">
            <Bus className="h-14 w-14 text-blue-600" />
          </div>
          <CardTitle className="text-3xl font-semibold text-center text-gray-800">
            Create an Account
          </CardTitle>
          <CardDescription className="text-center text-gray-500">
            Enter your details below to get started.
          </CardDescription>
        </CardHeader>
        <form onSubmit={handleSignUp}>
          <CardContent className="space-y-6">
            <div className="space-y-3">
              <Label htmlFor="name" className="font-medium text-gray-700">
                Name
              </Label>
              <Input
                id="name"
                placeholder="John Doe"
                required
                value={formData.name}
                onChange={handleInputChange}
                className="border border-gray-300 p-2 pl-3 rounded-lg focus:border-gray-500 focus:ring-gray-500"
              />
            </div>
            <div className="space-y-3">
              <Label htmlFor="email" className="font-medium text-gray-700">
                Email
              </Label>
              <Input
                id="email"
                placeholder="john@example.com"
                required
                type="email"
                value={formData.email}
                onChange={handleInputChange}
                className="border border-gray-300 rounded-lg p-2 pl-3 focus:border-gray-500 focus:ring-gray-500"
              />
            </div>
            <div className="space-y-3">
              <Label htmlFor="password" className="font-medium text-gray-700">
                Password
              </Label>
              <Input
                id="password"
                required
                type="password"
                value={formData.password}
                onChange={handleInputChange}
                className="border border-gray-300 rounded-lg p-2 pl-3 focus:border-gray-500 focus:ring-gray-500"
              />
            </div>
          </CardContent>
          <CardFooter className="flex flex-col space-y-5">
            <Button 
              type="submit"
              className="w-full bg-gray-800 text-white font-medium py-3 rounded-lg hover:bg-gray-700 transition-all duration-200"
            >
              Sign Up
            </Button>
          </CardFooter>
        </form>
        <p className="text-sm text-center text-gray-500 mt-4">
          Already have an account?{" "}
          <a
            href="/login"
            className="text-gray-800 hover:underline transition-all duration-200"
          >
            Log in
          </a>
        </p>
      </Card>
    </div>
  );
}
