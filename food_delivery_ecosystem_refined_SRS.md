# Software Requirements Specification (SRS)

## Food Delivery Ecosystem

  Document detail   Value
  ----------------- ------------------------------
  Project           Food Delivery Ecosystem
  Version           1.0
  Status            Draft --- for implementation
  Frontend          React
  Backend           Django REST Framework
  Database          MySQL
  Team              2 members
  Initial target    7-day MVP

------------------------------------------------------------------------

## 1. Purpose and Project Overview

The Food Delivery Ecosystem is a web-based platform that connects
customers, restaurants, delivery personnel, and administrators.

Customers can browse restaurants, order food, and follow order progress.
Restaurants can manage their menus and process orders. Delivery
personnel can view assigned deliveries and update delivery status.
Administrators manage the platform and monitor basic statistics.

The goal is to build a working MVP first, then add advanced features
incrementally.

## 2. Project Scope

### 2.1 Included in the Initial MVP

-   Customer, restaurant, delivery personnel, and admin accounts.
-   JWT authentication and role-based authorization.
-   Restaurant listing, details, and search.
-   Restaurant profile and food menu management.
-   Shopping cart with items from one restaurant per order.
-   Checkout and order placement.
-   Cash on Delivery (COD).
-   Restaurant order acceptance, rejection, and preparation updates.
-   Admin assignment of delivery personnel.
-   Delivery status updates.
-   Customer order history and status-based tracking.
-   Basic admin analytics.

### 2.2 Excluded from the Initial MVP

The following are future enhancements and are not required for the first
working version:

-   Online payment gateways, cards, and digital wallets.
-   Live GPS tracking and location waypoint logging.
-   Real-time notifications and WebSockets.
-   Coupons, discounts, and recommendation systems.
-   Advanced business intelligence and driver earnings reports.

## 3. Stakeholders and User Roles

  -----------------------------------------------------------------------
  Stakeholder                         Main responsibilities
  ----------------------------------- -----------------------------------
  Customer                            Browse restaurants, manage cart,
                                      place orders, and track orders

  Restaurant owner/staff              Manage restaurant information, food
                                      menu, and incoming orders

  Delivery personnel                  View assigned deliveries and update
                                      delivery progress

  Administrator                       Manage users and restaurants,
                                      assign delivery personnel, monitor
                                      orders, and view analytics
  -----------------------------------------------------------------------

**Access rule:** Each role must only access the features and data it is
authorized to use. Restaurant users must only manage their own
restaurant's data, and delivery personnel must only access their
assigned deliveries.

## 4. Functional Requirements

Requirements use unique IDs so they can be referenced during design,
implementation, and testing.

### 4.1 Authentication and User Management

  -----------------------------------------------------------------------
  ID                                  Requirement
  ----------------------------------- -----------------------------------
  FR-01                               The system shall allow users to
                                      register and log in.

  FR-02                               The system shall support Customer,
                                      Restaurant, Delivery Personnel, and
                                      Admin roles.

  FR-03                               The system shall authenticate API
                                      requests using JWT.

  FR-04                               Users shall be able to log out.

  FR-05                               Admin shall be able to manage user
                                      accounts.
  -----------------------------------------------------------------------

### 4.2 Restaurant Management

  -----------------------------------------------------------------------
  ID                                  Requirement
  ----------------------------------- -----------------------------------
  FR-06                               Customers shall be able to view
                                      available restaurants.

  FR-07                               Customers shall be able to search
                                      restaurants.

  FR-08                               Customers shall be able to view
                                      restaurant details and menus.

  FR-09                               Restaurant owners shall be able to
                                      create and update their restaurant
                                      profiles.
  -----------------------------------------------------------------------

### 4.3 Food and Menu Management

  -----------------------------------------------------------------------
  ID                                  Requirement
  ----------------------------------- -----------------------------------
  FR-10                               Restaurant owners shall be able to
                                      add, update, and delete food items.

  FR-11                               Restaurant owners shall be able to
                                      manage food names, descriptions,
                                      prices, and availability.

  FR-12                               Customers shall only be able to
                                      order available food items.
  -----------------------------------------------------------------------

### 4.4 Cart and Order Management

  -----------------------------------------------------------------------
  ID                                  Requirement
  ----------------------------------- -----------------------------------
  FR-13                               Customers shall be able to add food
                                      items to their cart.

  FR-14                               Customers shall be able to update
                                      quantities and remove cart items.

  FR-15                               A cart/order shall contain items
                                      from only one restaurant.

  FR-16                               Customers shall be able to place
                                      orders using a delivery address and
                                      contact number.

  FR-17                               The backend shall validate food
                                      availability and calculate the
                                      order total.

  FR-18                               Customers shall be able to select
                                      Cash on Delivery.

  FR-19                               Customers shall be able to view
                                      their order history and order
                                      details.

  FR-20                               Customers shall be able to cancel
                                      an order before the restaurant
                                      accepts it.
  -----------------------------------------------------------------------

### 4.5 Restaurant Order Management

  -----------------------------------------------------------------------
  ID                                  Requirement
  ----------------------------------- -----------------------------------
  FR-21                               Restaurant users shall be able to
                                      view orders placed with their
                                      restaurant.

  FR-22                               Restaurant users shall be able to
                                      accept or reject pending orders.

  FR-23                               Restaurant users shall be able to
                                      update accepted orders to Preparing
                                      and Ready for Pickup.

  FR-24                               Restaurant users shall only be able
                                      to manage their own restaurant's
                                      orders.
  -----------------------------------------------------------------------

### 4.6 Delivery Management

  -----------------------------------------------------------------------
  ID                                  Requirement
  ----------------------------------- -----------------------------------
  FR-25                               Admin shall be able to assign
                                      delivery personnel to ready orders.

  FR-26                               Delivery personnel shall be able to
                                      view their assigned deliveries.

  FR-27                               Delivery personnel shall be able to
                                      update delivery status to Picked
                                      Up, In Transit, and Delivered.

  FR-28                               Customers shall be able to view the
                                      current status of their orders.

  FR-29                               Delivery personnel shall only be
                                      able to update their assigned
                                      deliveries.
  -----------------------------------------------------------------------

### 4.7 Administration and Analytics

  -----------------------------------------------------------------------
  ID                                  Requirement
  ----------------------------------- -----------------------------------
  FR-30                               Admin shall be able to manage
                                      restaurants and user accounts.

  FR-31                               Admin shall be able to view and
                                      monitor all orders.

  FR-32                               Admin shall be able to view total
                                      orders and completed-order revenue.

  FR-33                               Admin shall be able to view basic
                                      order and restaurant statistics.
  -----------------------------------------------------------------------

## 5. Non-Functional Requirements

  -----------------------------------------------------------------------
  ID                                  Requirement
  ----------------------------------- -----------------------------------
  NFR-01                              The system shall securely hash user
                                      passwords.

  NFR-02                              The system shall use JWT
                                      authentication for protected API
                                      endpoints.

  NFR-03                              The backend shall enforce
                                      role-based and object-level
                                      permissions.

  NFR-04                              The backend shall validate user
                                      input and never trust prices or
                                      totals sent by the frontend.

  NFR-05                              Order creation shall maintain
                                      database consistency using
                                      appropriate database transactions.

  NFR-06                              The application interface shall be
                                      responsive on desktop and mobile
                                      screens.

  NFR-07                              The codebase shall be organized
                                      into maintainable React and Django
                                      modules.

  NFR-08                              The system shall use MySQL with
                                      relational constraints to maintain
                                      data integrity.

  NFR-09                              Secrets and database credentials
                                      shall be stored outside source
                                      control.
  -----------------------------------------------------------------------

## 6. Business Rules

These rules define how the application must behave.

1.  A customer can place an order from only one restaurant at a time.
2.  An order must contain at least one item.
3.  The backend is responsible for validating item availability and
    calculating prices and totals.
4.  The order must preserve the item name and unit price at the time of
    purchase.
5.  Restaurant users can only manage their own restaurant, menu, and
    orders.
6.  Only an administrator can assign delivery personnel.
7.  Delivery personnel can only access and update their assigned
    deliveries.
8.  Customers can cancel an order only while it is Pending.
9.  The initial payment method is Cash on Delivery.
10. COD payment is collected when the delivery is completed.
11. Order status and payment status must be stored separately.

## 7. Order and Payment Status

### 7.1 Order Lifecycle

Normal order flow:

`Pending → Accepted → Preparing → Ready for Pickup → Picked Up → In Transit → Delivered`

Alternative terminal states:

-   `Rejected` --- restaurant rejects the order.
-   `Cancelled` --- customer cancels before restaurant acceptance.

Only valid status transitions shall be allowed. For example, a
restaurant cannot mark an order as Delivered.

### 7.2 Payment Status

For the initial COD implementation:

-   `Pending` --- payment has not yet been collected.
-   `Paid` --- delivery personnel confirms collection of COD payment.

Payment status is separate from order status. An order can be Delivered
while its payment status is still Pending until collection is confirmed.

## 8. Use Case Diagram

``` mermaid
flowchart LR
    C[Customer]
    R[Restaurant Owner / Staff]
    D[Delivery Personnel]
    A[Administrator]

    subgraph System[Food Delivery Ecosystem]
        U1([Register and Login])
        U2([Browse Restaurants and Menus])
        U3([Manage Cart])
        U4([Place COD Order])
        U5([View Order History and Status])
        U6([Manage Restaurant Profile])
        U7([Manage Food Menu])
        U8([Process Restaurant Orders])
        U9([View Assigned Deliveries])
        U10([Update Delivery Status])
        U11([Manage Users and Restaurants])
        U12([Assign Delivery Personnel])
        U13([Monitor Orders and Analytics])
    end

    C --- U1
    C --- U2
    C --- U3
    C --- U4
    C --- U5

    R --- U1
    R --- U6
    R --- U7
    R --- U8

    D --- U1
    D --- U9
    D --- U10

    A --- U1
    A --- U11
    A --- U12
    A --- U13
```

## 9. Main Use Case Descriptions

### UC-01: Customer Places an Order

-   **Actor:** Customer
-   **Preconditions:** Customer is logged in and the cart contains
    available items from one restaurant.
-   **Main flow:**
    1.  Customer browses a restaurant menu.
    2.  Customer adds food items to the cart.
    3.  Customer proceeds to checkout.
    4.  Customer provides a delivery address and contact number.
    5.  Customer selects Cash on Delivery and confirms the order.
    6.  Backend validates availability and calculates the total.
    7.  System creates the order and its order items.
-   **Alternative flows:** Cart is empty, food is unavailable, or the
    request contains invalid data.
-   **Postcondition:** Order is saved with Pending status and appears in
    the customer's order history and restaurant's order list.

### UC-02: Restaurant Processes an Order

-   **Actor:** Restaurant owner/staff
-   **Preconditions:** Restaurant user is logged in and a Pending order
    belongs to their restaurant.
-   **Main flow:**
    1.  Restaurant user views incoming orders.
    2.  User accepts the order.
    3.  User updates the order to Preparing.
    4.  User marks the order Ready for Pickup.
-   **Alternative flow:** Restaurant rejects the Pending order.
-   **Postcondition:** Order status is updated and visible to authorized
    users.

### UC-03: Admin Assigns Delivery Personnel

-   **Actor:** Administrator
-   **Preconditions:** Order is Ready for Pickup.
-   **Main flow:**
    1.  Admin views orders ready for delivery.
    2.  Admin selects an available delivery person.
    3.  Admin assigns the delivery person to the order.
    4.  System records the assignment.
-   **Alternative flow:** No suitable delivery person is available.
-   **Postcondition:** The assigned delivery person can view the
    delivery.

### UC-04: Delivery Personnel Completes a Delivery

-   **Actor:** Delivery personnel
-   **Preconditions:** A delivery has been assigned to the logged-in
    delivery person.
-   **Main flow:**
    1.  Delivery person views assigned deliveries.
    2.  Delivery person picks up the order and updates its status.
    3.  Delivery person updates the status to In Transit.
    4.  Delivery person delivers the food and confirms COD collection.
    5.  Delivery person marks the order Delivered.
-   **Alternative flow:** Delivery cannot be completed; the issue is
    reported for admin handling.
-   **Postcondition:** Order status is Delivered and payment status is
    updated to Paid after collection is confirmed.

### UC-05: Customer Tracks an Order

-   **Actor:** Customer
-   **Preconditions:** Customer owns the selected order.
-   **Main flow:**
    1.  Customer opens order history.
    2.  Customer selects an order.
    3.  System displays the current order status and relevant status
        information.
-   **Postcondition:** Customer can see the latest status of their
    order.

### UC-06: Admin Views Analytics

-   **Actor:** Administrator
-   **Preconditions:** Administrator is authenticated.
-   **Main flow:**
    1.  Admin opens the dashboard.
    2.  System displays total orders, completed orders, completed-order
        revenue, and basic restaurant statistics.
-   **Postcondition:** Admin can view the available platform statistics.

## 10. Constraints and Assumptions

-   The frontend must use React.
-   The backend must use Django REST Framework.
-   The database must use MySQL.
-   The initial payment method is Cash on Delivery.
-   Initial delivery tracking is status-based, not GPS-based.
-   One order belongs to one restaurant.
-   Delivery personnel are assigned by an administrator.
-   The initial target is a working MVP within seven days;
    production-level scalability and advanced features are outside this
    target.

## 11. Future Enhancements

These features may be considered after the MVP is working:

-   Online payment gateway integration.
-   Live GPS delivery tracking.
-   Real-time notifications using WebSockets.
-   Customer reviews and ratings.
-   Coupons and promotional offers.
-   Advanced restaurant and sales analytics.
-   Food recommendation features.

------------------------------------------------------------------------

## 12. Implementation Reference

The requirements above should guide the next development phases.

  -----------------------------------------------------------------------
  Development phase                   Main output
  ----------------------------------- -----------------------------------
  Software Design                     ER diagram, database schema, class
                                      and sequence diagrams, wireframes

  Backend                             Django apps, models, serializers,
                                      APIs, permissions

  Frontend                            React pages, components, routing,
                                      API integration

  Testing                             API tests, integration tests, test
                                      cases and reports

  Finalization                        User manual, installation guide,
                                      final SRS and SDD
  -----------------------------------------------------------------------

**Document maintenance:** If the team changes an agreed requirement,
update this document and its requirement ID before or alongside
implementation.
